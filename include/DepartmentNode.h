// DepartmentNode.h
// Purpose: One node of the department general tree. A node stores a
//          department name, a pointer to its parent, its depth, and any
//          number of children (in insertion order).
// Author:  Dabira Olubobola (Member C)

#ifndef DEPARTMENTNODE_H
#define DEPARTMENTNODE_H

#include <string>
#include <vector>

struct DepartmentNode {
    std::string name;                       // spelling from the first accepted record
    DepartmentNode* parent;                 // nullptr for the root
    int depth;                              // edges from the root (root = 0)
    std::vector<DepartmentNode*> children;  // siblings kept in insertion order

    // Creates a node with the given name, parent, and depth.
    DepartmentNode(const std::string& n, DepartmentNode* p, int d)
        : name(n), parent(p), depth(d) {}
};

#endif

