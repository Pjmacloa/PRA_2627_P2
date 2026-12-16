CXX = g++
CXXFLAGS = -Wall -std=c++17

all: bin/testTableEntry bin/testHashTable bin/testBSNode bin/testBSTree bin/testBSTreeDict

bin/testTableEntry: testTableEntry.cpp TableEntry.h
	mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ testTableEntry.cpp

bin/testHashTable: testHashTable.cpp HashTable.h Dict.h TableEntry.h ListLinked.h List.h Node.h
	mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ testHashTable.cpp

bin/testBSNode: testBSNode.cpp BSNode.h
	mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ testBSNode.cpp

bin/testBSTree: testBSTree.cpp BSTree.h BSNode.h
	mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ testBSTree.cpp

bin/testBSTreeDict: testBSTreeDict.cpp BSTreeDict.h BSTree.h BSNode.h Dict.h TableEntry.h
	mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ testBSTreeDict.cpp

clean:
	rm -rf *.o *.gch *.pch bin
