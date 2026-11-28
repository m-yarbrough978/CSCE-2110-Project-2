CSCE 2110 Project 2 - Campus Navigation and Facilities Directory

Purpose

The purpose of this program is to create a navigation system and facilities
directory for a university or school. This program gave our group experience
with building complex data structures like hash tables, trees, and graphs.

Build/Run Commands

WARNING: Make sure MinGw is installed and works on the device you wish to
compile this program on.

The build/run commands for this program are as follows:

1. Open Windows PowerShell
2. Navigate to the directory where the files of this program are
3. Put all the header and source files into one folder (either the main
folder or a different folder) Also, if you want to test other data files,
change the specific .open("") line in main.cpp to the name of the file 
you want to test.
4. Make sure that PowerShell is currently in the folder where the source
and header files are
5. Type this line into PowerShell :

	g++ main.cpp HashTable.h HashTable.cpp Facility.h Facility.cpp BFS.h BFS.cpp DepartmentMenu.cpp DepartmentMenu.h CampusGraph.h CampusGraph.cpp DepartmentTree.h DepartmentTree.cpp DepartmentNode.h StringUtils.h StringUtils.cpp -o CampNav+FacDir.exe

6. Run the executable file by typing it ".\CampNav+FacDir.exe" into PowerShell

Layout

The program contains 8 header files and 9 source files. The source file, "main.cpp",
contains the menu, and the menu options (and the #include"***.h" statements) connect
it to the header files and other source files. The functions for each class are defined
in the header files and implemented in their respective source files. main.cpp also loads
the .txt in the specified order and prints lines that state whether or not the files
loaded properly and/or rejected any lines. The ZIP file and GitHub also include the
following required .txt files: README, design_document, test_results, and
CONTRIBUTIONS. It also contains an appropriate .gitignore file and all four original
data files.

Data-Directory Argument


