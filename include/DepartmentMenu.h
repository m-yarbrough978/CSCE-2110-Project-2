// DepartmentMenu.h 
// Purpose: Menu handlers for the department tree options, so main.cpp only
//          has to call one function per menu choice. Every prompt reads a
//          full line with getline, so names may contain spaces.
// Author:  Dabira Olubobola (Member C)
//
// NOTE for main.cpp: read the menu choice with getline (or discard the rest
// of the line after cin >> choice) so no leftover newline reaches these
// handlers.

#ifndef DEPARTMENTMENU_H 
#define DEPARTMENTMENU_H

#include <iostream>
#include "DepartmentTree.h"

// M1 option 6 / Final option 9: add a department.
void menuAddDepartment(DepartmentTree& tree, std::istream& in = std::cin, std::ostream& out = std::cout);

// M1 option 7 / Final option 10: search a department.
void menuSearchDepartment(const DepartmentTree& tree, std::istream& in = std::cin, std::ostream& out = std::cout);

// M1 option 8 / Final option 11: indented hierarchy.
void menuDisplayHierarchy(const DepartmentTree& tree, std::ostream& out = std::cout);

// M1 option 9 / Final option 12: preorder sequence.
void menuPreorder(const DepartmentTree& tree, std::ostream& out = std::cout);

// Final option 13: postorder sequence.
void menuPostorder(const DepartmentTree& tree, std::ostream& out = std::cout);

// Final option 14: level-order sequence.
void menuLevelOrder(const DepartmentTree& tree, std::ostream& out = std::cout);

// Final option 15: department statistics.
void menuDepartmentStatistics(const DepartmentTree& tree, std::ostream& out = std::cout);

#endif
