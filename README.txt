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
5. *Type this line into PowerShell :

**
	g++ main.cpp HashTable.h HashTable.cpp Facility.h Facility.cpp BFS.h BFS.cpp DepartmentMenu.cpp DepartmentMenu.h CampusGraph.h CampusGraph.cpp DepartmentTree.h DepartmentTree.cpp DepartmentNode.h StringUtils.h StringUtils.cpp

6. Run the executable file by typing it ".\a.exe" into PowerShell

*If the 4 data files that are opened are changed for testing, make sure to
compile the code using the same line, EXCEPT the -o CampNav+FacDir.exe at
the end. The program will not compile if you change something in the code
and try to compile it again with the -o ... at the end because it might
think it remembers an old version of the code.

**Don't compile DepartmentTree.h, DepartmentTree.cpp, DepartmentNode.h, StringUtils.h, StringUtils.cpp, DepartmentMenu.cpp,
and DepartmentMenu.h with the other files because they will cause a compilation error

Directory Layout

The program contains 8 header files and 9 source files. The source file, "main.cpp",
contains the menu, and the menu options (and the #include"***.h" statements) connect
it to the header files and other source files. The functions for each class are defined
in the header files (in the include folder) and implemented in their respective source
files (in the src folder). main.cpp also loads the .txt in the specified order and prints
lines that state whether or not the files loaded properly and/or rejected any lines.
The ZIP file and GitHub also include the following required .txt files: README,
design_document, test_results, and CONTRIBUTIONS. It also contains an appropriate .gitignore
file and all four original data files (in the data folder). The testdata folder holds the
files used to test specific parts of the program.

Data-Directory Argument


Module Overview

- CampusGraph: Stores all the campus buildings and the connections between them. This allows the
program to add buildings, connect buildings, search for buildings, and display information about 
the campus layout.
- BFS: BFS is used to travel through the campus graph. It can show the order in which buildings
are visited, how far they are from the starting building, and which buildings can be reached.
It can also find the shortest path between two buildings.

Hash Function

key = (ACSII(facID[0]) + ACSII(facID[1]) + ACSII(facID[2]) + ACSII(facID[3])) % numBuckets

where facID is the string passed to the hash function and numBuckets = 241

Collision Strategy

The code uses linear probing to identify collisions. I chose to use linear probing because
I understand it better than Separate Chaining, so I felt it was the best for our program.
Separate Chaining also requires more memory than Linear Probing (since it uses a linked list),
and we're already using memory with the tree and undirected graph.

Graph Representation

The campus graph uses an adjacency list to store buildings and their connections. Each building is
stored in a vector and contains its name along with a list of the other buildings it is connected to. 
The connections are undirected, meaning if Building A is connected to Building B, Building B is also connected 
to Building A. The program also prevents duplicate connections and doesn't allow buildings to connect to 
themselves. The graph can display all buildings and their connections, count the total number of buildings 
and connections, and find isolated buildings or separate connected groups. The program uses BFS to explore 
the graph. It uses a queue to keep track of which building to visit next and records the distance from the 
starting building. BFS is also used to find the shortest path between two buildings. The program keeps track
of each building's previous building so it can put the shortest path together and display the total 
number of connections.
