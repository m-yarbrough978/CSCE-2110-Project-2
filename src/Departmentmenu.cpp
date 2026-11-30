// DepartmentMenu.cpp
// Purpose: Prompts and messages for the department tree menu options.
//          Data-structure work stays in DepartmentTree.
// Author:  Dabira Olubobola  (Member C)

#include "DepartmentMenu.h"

#include <string>

using dept_util::trim;

namespace {
// Prints a prompt and reads one full line; returns the trimmed text
// (empty on blank input or end of input).
std::string promptLine(const std::string& prompt, std::istream& in, std::ostream& out) {
    out << prompt;
    std::string line;
    if (!std::getline(in, line)) {
        in.clear();
        return "";
    }
    return trim(line);
}
} // namespace

// Adds a department. An empty tree makes it the root without asking for a parent.
void menuAddDepartment(DepartmentTree& tree, std::istream& in, std::ostream& out) {
    std::string name = promptLine("Enter new department name: ", in, out);
    if (name.empty()) {
        out << "Error: department name cannot be blank.\n";
        return;
    }

    if (tree.isEmpty()) {
        tree.addDepartment(name, "");
        out << "Added \"" << name << "\" as the root department.\n";
        return;
    }

    // Check the name before asking for a parent so the user gets the error right away.
    if (tree.find(name) != nullptr) {
        out << "Error: department \"" << name << "\" already exists. Tree unchanged.\n";
        return;
    }

    std::string parent = promptLine("Enter parent department name: ", in, out);
    if (parent.empty()) {
        out << "Error: parent name cannot be blank.\n";
        return;
    }

    switch (tree.addDepartment(name, parent)) {
        case AddResult::Added: {
            const DepartmentNode* p = tree.find(parent);
            out << "Added \"" << name << "\" under \"" << p->name << "\".\n";
            break;
        }
        case AddResult::UnknownParent:
            out << "Error: parent department \"" << parent << "\" not found. Tree unchanged.\n";
            break;
        case AddResult::Duplicate:
            out << "Error: department \"" << name << "\" already exists. Tree unchanged.\n";
            break;
        default:
            out << "Error: department could not be added. Tree unchanged.\n";
            break;
    }
}

// Searches by name (ignoring case) and shows its details.
void menuSearchDepartment(const DepartmentTree& tree, std::istream& in, std::ostream& out) {
    std::string name = promptLine("Enter department name to search: ", in, out);
    if (name.empty()) {
        out << "Error: department name cannot be blank.\n";
        return;
    }
    if (tree.isEmpty()) {
        out << "The department tree is empty.\n";
        return;
    }
    tree.displaySearch(name, out);
}

// Shows the indented hierarchy.
void menuDisplayHierarchy(const DepartmentTree& tree, std::ostream& out) {
    tree.displayHierarchy(out);
}

// Shows the preorder sequence.
void menuPreorder(const DepartmentTree& tree, std::ostream& out) {
    tree.displayPreorder(out);
}

// Shows the postorder sequence.
void menuPostorder(const DepartmentTree& tree, std::ostream& out) {
    tree.displayPostorder(out);
}

// Shows the level-order sequence.
void menuLevelOrder(const DepartmentTree& tree, std::ostream& out) {
    tree.displayLevelOrder(out);
}

// Shows total departments, leaves, and height.
void menuDepartmentStatistics(const DepartmentTree& tree, std::ostream& out) {
    tree.displayStatistics(out);
}
