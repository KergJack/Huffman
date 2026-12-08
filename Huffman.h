// This class gives the outline for the huffman tree and our main methods which will be used
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      October 4, 2026



#pragma once
#include <string>
#include <fstream>

using namespace std;

class Huffman
{
public:

	Huffman(); //constructor

	~Huffman(); //destructor

	void MakeTreeBuilder(string inputFile,string outputFile);

	void EncodeFile(string inputFile,string outputFile);

	void DecodeFile(string inputFile,string outputFile);

	void EncodeFileWithTree(string inputFile,string treeFile,string outputFile);

	void DisplayHelp();

private:

	struct node //tree node
	{
		unsigned char character; //stored byte

		unsigned int count = 0; //frequency

		int index = -1; //table position

		node* left = NULL; //left child

		node* right = NULL; //right child
	};

	node* root = NULL; //root node

	node* nodes[256]; //node array

	unsigned int frequency[256]; //character counts

	string codeTable[256]; //huffman codes

	unsigned char treeBuilder[510]; //tree builder data

	int treeBuilderIndex = 0; //current position in tree builder

	void countCharacters(string fileName);

	void buildTree();

	void buildCodeTable(node* p,string code);

	void clearHelper(node* p);

	void resetData(); //clear arrays

	void writeTreeBuilder(ofstream& fout); //write 510 bytes

	void readTreeBuilder(ifstream& fin); //read 510 bytes

	void rebuildTree(); //recreate tree from tree builder

};