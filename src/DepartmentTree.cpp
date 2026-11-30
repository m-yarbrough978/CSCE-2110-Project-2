// DepartmentTree.cpp
// Purpose: Implementation of the department general tree: file loading
//          and validation, add, search, traversals, display, statistics,
//          and memory cleanup.
// Author:  Dabira Olubobola (Member C)

#include "DepartmentTree.h"

#include <fstream>
#include <queue>

// ---------------------------------------------------------------------------
// Utility helpers
// ---------------------------------------------------------------------------
namespace dept_util {

// Removes leading/trailing spaces, tabs, carriage returns, and newlines.
std::string trim(const std::string& s) {
    const std::string ws = " \t\r\n";
    std::size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos) return "";
    std::size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

// Returns a copy with ASCII letters converted to lowercase.
std::string toLower(const std::string& s) {
    std::string r = s;
    for (char& c : r) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return r;
}

} // namespace dept_util

using dept_util::trim;
using dept_util::toLower;

namespace {
// Splits a line on '|' into raw fields (an empty trailing field is kept,
// so "A|B|" gives three fields).
std::vector<std::string> splitFields(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    for (char c : line) {
        if (c == '|') {
            fields.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    fields.push_back(current);
    return fields;
}
} // namespace

// ---------------------------------------------------------------------------
// Construction / destruction
// ---------------------------------------------------------------------------

// Creates an empty tree.
DepartmentTree::DepartmentTree() : root(nullptr), count(0) {}

// Frees every node in the tree.
DepartmentTree::~DepartmentTree() {
    destroyRec(root);
    root = nullptr;
    count = 0;
}

// Deletes children first, then the node itself (postorder).
void DepartmentTree::destroyRec(DepartmentNode* node) {
    if (node == nullptr) return;
    for (DepartmentNode* child : node->children) destroyRec(child);
    delete node;
}

// ---------------------------------------------------------------------------
// Loading
// ---------------------------------------------------------------------------

// Reads departments.txt line by line, validating each record.
void DepartmentTree::loadFromFile(const std::string& path, const std::string& displayName,
                                  std::ostream& out) {
    int accepted = 0;
    int rejected = 0;

    std::ifstream in(path);
    if (!in) {
        out << "Error: could not open " << displayName
            << "; treating it as empty.\n";
        out << displayName << ": " << accepted << " accepted, "
            << rejected << " rejected\n";
        return;
    }

    std::string line;
    int lineNumber = 0;
    while (std::getline(in, line)) {
        ++lineNumber;
        std::string trimmed = trim(line);
        if (trimmed.empty() || trimmed[0] == '#') continue;   // blank or comment

        std::vector<std::string> fields = splitFields(line);
        std::string reason;

        if (fields.size() != 2) {
            reason = "expected 2 fields (DepartmentName|ParentName), found "
                     + std::to_string(fields.size());
        } else {
            std::string name = trim(fields[0]);
            std::string parent = trim(fields[1]);
            if (name.empty()) {
                reason = "empty department name";
            } else if (parent.empty()) {
                reason = "empty parent name";
            } else {
                switch (addFromRecord(name, parent)) {
                    case AddResult::Added:
                        break;
                    case AddResult::NeedsNoneRoot:
                        reason = "first department must use NONE as parent (unknown parent '"
                                 + parent + "')";
                        break;
                    case AddResult::RootExists:
                        reason = "root already exists; parent NONE is only allowed for the first department";
                        break;
                    case AddResult::UnknownParent:
                        reason = "unknown parent '" + parent + "'";
                        break;
                    case AddResult::Duplicate:
                        reason = "duplicate department name '" + name + "'";
                        break;
                    case AddResult::EmptyName:
                        reason = "empty department name";
                        break;
                }
            }
        }

        if (reason.empty()) {
            ++accepted;
        } else {
            ++rejected;
            out << "Warning: " << displayName << " line " << lineNumber
                << ": " << reason << " -- record skipped.\n";
        }
    }

    out << displayName << ": " << accepted << " accepted, "
        << rejected << " rejected\n";
}

// Applies the file rules: the first department uses NONE; later ones
// need an earlier accepted parent. Check order: unknown reference, then duplicate.
AddResult DepartmentTree::addFromRecord(const std::string& rawName, const std::string& rawParent) {
    std::string name = trim(rawName);
    std::string parentName = trim(rawParent);
    if (name.empty()) return AddResult::EmptyName;

    bool parentIsNone = (toLower(parentName) == "none");

    if (root == nullptr) {
        if (!parentIsNone) return AddResult::NeedsNoneRoot;
        root = new DepartmentNode(name, nullptr, 0);
        ++count;
        return AddResult::Added;
    }

    if (parentIsNone) return AddResult::RootExists;

    DepartmentNode* parent = findMutable(parentName);
    if (parent == nullptr) return AddResult::UnknownParent;
    if (findMutable(name) != nullptr) return AddResult::Duplicate;

    parent->children.push_back(new DepartmentNode(name, parent, parent->depth + 1));
    ++count;
    return AddResult::Added;
}

// Menu add: an empty tree takes the name as root; otherwise the parent
// must exist and the name must be new. The tree is unchanged on error.
AddResult DepartmentTree::addDepartment(const std::string& rawName, const std::string& rawParent) {
    std::string name = trim(rawName);
    if (name.empty()) return AddResult::EmptyName;

    if (root == nullptr) {
        root = new DepartmentNode(name, nullptr, 0);
        ++count;
        return AddResult::Added;
    }

    if (findMutable(name) != nullptr) return AddResult::Duplicate;
    DepartmentNode* parent = findMutable(rawParent);
    if (parent == nullptr) return AddResult::UnknownParent;

    parent->children.push_back(new DepartmentNode(name, parent, parent->depth + 1));
    ++count;
    return AddResult::Added;
}

// ---------------------------------------------------------------------------
// Search
// ---------------------------------------------------------------------------

// Recursive preorder search comparing lowercase names.
DepartmentNode* DepartmentTree::findRec(DepartmentNode* node, const std::string& lowerName) {
    if (node == nullptr) return nullptr;
    if (toLower(node->name) == lowerName) return node;
    for (DepartmentNode* child : node->children) {
        DepartmentNode* hit = findRec(child, lowerName);
        if (hit != nullptr) return hit;
    }
    return nullptr;
}

// Trims and lowercases the name, then searches the tree.
DepartmentNode* DepartmentTree::findMutable(const std::string& name) const {
    std::string key = toLower(trim(name));
    if (key.empty()) return nullptr;
    return findRec(root, key);
}

// Public read-only search.
const DepartmentNode* DepartmentTree::find(const std::string& name) const {
    return findMutable(name);
}

// True when no departments are loaded.
bool DepartmentTree::isEmpty() const { return root == nullptr; }

// Returns the root (nullptr when empty).
const DepartmentNode* DepartmentTree::getRoot() const { return root; }

// ---------------------------------------------------------------------------
// Traversals
// ---------------------------------------------------------------------------

// Visit node, then each child in insertion order.
void DepartmentTree::preorderRec(const DepartmentNode* node, std::vector<const DepartmentNode*>& out) {
    if (node == nullptr) return;
    out.push_back(node);
    for (const DepartmentNode* child : node->children) preorderRec(child, out);
}

// Visit each child in insertion order, then the node.
void DepartmentTree::postorderRec(const DepartmentNode* node, std::vector<const DepartmentNode*>& out) {
    if (node == nullptr) return;
    for (const DepartmentNode* child : node->children) postorderRec(child, out);
    out.push_back(node);
}

// Returns nodes in preorder.
std::vector<const DepartmentNode*> DepartmentTree::preorder() const {
    std::vector<const DepartmentNode*> result;
    preorderRec(root, result);
    return result;
}

// Returns nodes in postorder.
std::vector<const DepartmentNode*> DepartmentTree::postorder() const {
    std::vector<const DepartmentNode*> result;
    postorderRec(root, result);
    return result;
}

// Returns nodes level by level using a queue; siblings in insertion order.
std::vector<const DepartmentNode*> DepartmentTree::levelOrder() const {
    std::vector<const DepartmentNode*> result;
    if (root == nullptr) return result;
    std::queue<const DepartmentNode*> q;
    q.push(root);
    while (!q.empty()) {
        const DepartmentNode* node = q.front();
        q.pop();
        result.push_back(node);
        for (const DepartmentNode* child : node->children) q.push(child);
    }
    return result;
}

// ---------------------------------------------------------------------------
// Statistics
// ---------------------------------------------------------------------------

// Number of departments in the tree.
int DepartmentTree::totalDepartments() const { return count; }

// Number of nodes with no children (a root-only tree has 1 leaf).
int DepartmentTree::leafCount() const {
    int leaves = 0;
    for (const DepartmentNode* node : preorder()) {
        if (node->children.empty()) ++leaves;
    }
    return leaves;
}

// Maximum depth of any node; -1 when the tree is empty.
int DepartmentTree::height() const {
    int h = -1;
    for (const DepartmentNode* node : preorder()) {
        if (node->depth > h) h = node->depth;
    }
    return h;
}

// ---------------------------------------------------------------------------
// Display
// ---------------------------------------------------------------------------

// Preorder listing, four spaces of indentation per depth level.
void DepartmentTree::displayHierarchy(std::ostream& out) const {
    if (root == nullptr) {
        out << "The department tree is empty.\n";
        return;
    }
    out << "Department hierarchy:\n";
    for (const DepartmentNode* node : preorder()) {
        out << std::string(static_cast<std::size_t>(node->depth) * 4, ' ')
            << node->name << '\n';
    }
}

// Shows name, parent (None for root), direct-child count, and depth.
void DepartmentTree::displaySearch(const std::string& name, std::ostream& out) const {
    const DepartmentNode* node = find(name);
    if (node == nullptr) {
        out << "Department not found: " << trim(name) << '\n';
        return;
    }
    out << "Department found:\n";
    out << "  Name:        " << node->name << '\n';
    out << "  Parent:      " << (node->parent ? node->parent->name : std::string("None")) << '\n';
    out << "  Children:    " << node->children.size() << '\n';
    out << "  Depth:       " << node->depth << '\n';
}

// Prints a traversal as one line: A -> B -> C, plus a count.
void DepartmentTree::printSequence(const std::string& title,
                                   const std::vector<const DepartmentNode*>& seq,
                                   std::ostream& out) {
    if (seq.empty()) {
        out << "The department tree is empty.\n";
        return;
    }
    out << title << ":\n";
    for (std::size_t i = 0; i < seq.size(); ++i) {
        if (i > 0) out << " -> ";
        out << seq[i]->name;
    }
    out << "\nDepartments visited: " << seq.size() << '\n';
}

// Preorder sequence without indentation.
void DepartmentTree::displayPreorder(std::ostream& out) const {
    printSequence("Preorder traversal", preorder(), out);
}

// Postorder sequence.
void DepartmentTree::displayPostorder(std::ostream& out) const {
    printSequence("Postorder traversal", postorder(), out);
}

// Level-order sequence.
void DepartmentTree::displayLevelOrder(std::ostream& out) const {
    printSequence("Level-order traversal", levelOrder(), out);
}

// Total departments, leaves, and height (N/A when empty).
void DepartmentTree::displayStatistics(std::ostream& out) const {
    if (root == nullptr) {
        out << "No departments are loaded.\n";
        out << "Total departments: 0\n";
        out << "Leaf departments: 0\n";
        out << "Tree height: N/A\n";
        return;
    }
    out << "Total departments: " << totalDepartments() << '\n';
    out << "Leaf departments: " << leafCount() << '\n';
    out << "Tree height: " << height() << '\n';
}
