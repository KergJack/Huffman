// This class fully writes the code for the methods and how they work to do the commands needed
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      October 4, 2026

#include "Huffman.h"
#include <chrono>
#include <iostream>
#include <fstream>

using namespace std;
long inputBytes = 0; //for bytes in
long outputBytes = 0;
Huffman::Huffman() //constructor
{
	root = NULL;

	treeBuilderIndex = 0;

	for (int i = 0; i < 256; i++)
	{
		frequency[i] = 0;

		codeTable[i] = "";

		nodes[i] = NULL;
	}

	for (int i = 0; i < 510; i++)
	{
		treeBuilder[i] = 0;
	}
}

Huffman::~Huffman() //destructor
{
	clearHelper(root);
}

void Huffman::countCharacters(string fileName)
{
	
	for (int i = 0; i < 256; i++)
	{
		frequency[i] = 0;
	}

	ifstream fin(fileName, ios::binary);

	if (!fin)
	{
		cout << "Unable to open file" << endl;

		return;
	}

	unsigned char c;

	while (fin.read((char*)&c, 1))
	{
		frequency[c]++;

		inputBytes++;
	}

	fin.close();
}

void Huffman::buildTree()
{
	treeBuilderIndex = 0;

	for (int i = 0; i < 256; i++)
	{
		nodes[i] = new node;

		nodes[i]->character = i;

		nodes[i]->count = frequency[i];

		nodes[i]->index = i;

		nodes[i]->left = NULL;

		nodes[i]->right = NULL;
	}

	for (int pass = 0; pass < 255; pass++)
	{
		int first = -1;

		int second = -1;

			// find smallest node

			for (int i = 0; i < 256; i++)
			{
				if (nodes[i] == NULL)
				{
					continue;
				}

				if (first == -1)
				{
					first = i;
				}
				else if (nodes[i]->count < nodes[first]->count)
				{
					first = i;
				}
			}

			// find second smallest node

			for (int i = 0; i < 256; i++)
			{
				if (nodes[i] == NULL || i == first)
				{
					continue;
				}

				if (second == -1)
				{
					second = i;
				}
				else if (nodes[i]->count < nodes[second]->count)
				{
					second = i;
				}
			}

			// merge code here
		

		treeBuilder[treeBuilderIndex++] = first;

		treeBuilder[treeBuilderIndex++] = second;

		node* parent = new node;

		parent->index = first;

		parent->count = nodes[first]->count + nodes[second]->count;

		parent->left = nodes[first];

		parent->right = nodes[second];

		nodes[first] = parent;

		nodes[second] = NULL;
	}

	
	
	for (int i = 0; i < 256; i++)
	{
		if (nodes[i] != NULL)
		{
			root = nodes[i];

			break;
		}
	}



}


void Huffman::buildCodeTable(node* p,string code)
{
	if (p == NULL)
	{
		return;
	}

	if (p->left == NULL && p->right == NULL)
	{
		codeTable[p->character] = code;

		return;
	}

	buildCodeTable(p->left,code + "0");

	buildCodeTable(p->right,code + "1");
}

void Huffman::clearHelper(node* p)
{
	if (p == NULL)
	{
		return;
	}

	clearHelper(p->left);

	clearHelper(p->right);

	delete p;
}

void Huffman::resetData()
{
	clearHelper(root);

	root = NULL;

	treeBuilderIndex = 0;

	for (int i = 0; i < 256; i++)
	{
		frequency[i] = 0;

		codeTable[i] = "";

		nodes[i] = NULL;
	}

	for (int i = 0; i < 510; i++)
	{
		treeBuilder[i] = 0;
	}
}

void Huffman::writeTreeBuilder(ofstream& fout)
{
	if (!fout)
	{
		cout << "Unable to write tree builder"
			<< endl;

		return;
	}

	for (int i = 0; i < 510; i++)
	{
		fout.write((char*)&treeBuilder[i],1);
		outputBytes++;
	}
}

void Huffman::readTreeBuilder(ifstream& fin)
{
	if (!fin)
	{
		cout << "Unable to read tree builder"
			<< endl;

		return;
	}

	for (int i = 0; i < 510; i++)
	{
		fin.read((char*)&treeBuilder[i],1);
	}
}

void Huffman::rebuildTree()
{
	clearHelper(root);

	root = NULL;

	for (int i = 0; i < 256; i++)
	{
		nodes[i] = new node;

		nodes[i]->character = i;

		nodes[i]->count = 0;

		nodes[i]->index = i;

		nodes[i]->left = NULL;

		nodes[i]->right = NULL;
	}

	int position = 0;

	while (position < 510)
	{
		int first = treeBuilder[position++];

		int second = treeBuilder[position++];

		node* parent = new node;

		parent->count = 0;

		parent->index = first;

		parent->left = nodes[first];

		parent->right = nodes[second];

		nodes[first] = parent;

		nodes[second] = NULL;
	}

	for (int i = 0; i < 256; i++)
	{
		if (nodes[i] != NULL)
		{
			root = nodes[i];

			break;
		}
	}



}

void Huffman::DisplayHelp()
{
	cout << "HUFF -h" << endl;

	cout << "HUFF -?" << endl;

	cout << "HUFF -help" << endl;

	cout << "HUFF -me -i:file1 [-o:file2]" << endl;

	cout << "HUFF -md -i:file1 -o:file2" << endl;

	cout << "HUFF -mt -i:file1 [-o:file2]" << endl;

	cout << "HUFF -met -i:file1 -t:file2 [-o:file3]" << endl;
}

void Huffman::MakeTreeBuilder(string inputFile,string outputFile)
{

	auto startTime = chrono::high_resolution_clock::now();

	resetData();

	countCharacters(inputFile);

	buildTree();

	ofstream fout(outputFile,ios::binary);

	if (!fout)
	{
		cout << "Unable to create file"
			<< endl;

		return;
	}

	writeTreeBuilder(fout);

	fout.close();

	auto endTime = chrono::high_resolution_clock::now();
	double elapsedTime = chrono::duration<double>(endTime - startTime).count();
	elapsedTime = ((int)(elapsedTime * 1000)) / 1000.0;
	cout << "Time: " << elapsedTime << " seconds"
		<< endl;
}

void Huffman::EncodeFile(string inputFile,string outputFile)
{

	auto startTime = chrono::high_resolution_clock::now();


	resetData();

	countCharacters(inputFile);

	buildTree();

	buildCodeTable(root, "");


	ifstream fin(inputFile,ios::binary);

	if (!fin)
	{
		cout << "Unable to open file"
			<< endl;

		return;
	}

	ofstream fout(outputFile,ios::binary);

	if (!fout)
	{
		cout << "Unable to create file"
			<< endl;

		fin.close();

		return;
	}

	writeTreeBuilder(fout);

	unsigned char outByte = 0;

	int bitCount = 0;

	unsigned char c;

	while (fin.read((char*)&c, 1))
	{
		string code = codeTable[c];

		for (int i = 0;i < (int)code.length();i++)
		{
			outByte = outByte << 1;

			if (code[i] == '1')
			{
				outByte = outByte | 1;
			}

			bitCount++;

			if (bitCount == 8)
			{
				fout.write((char*)&outByte,1);
				outputBytes++;
				outByte = 0;

				bitCount = 0;
			}
		}
	}

	if (bitCount > 0)
	{
		outByte = outByte << (8 - bitCount);

		fout.write((char*)&outByte,1);
		outputBytes++;
	}

	fin.close();

	fout.close();

	auto endTime = chrono::high_resolution_clock::now();
	double elapsedTime = chrono::duration<double>(endTime - startTime).count(); //clock for output
	elapsedTime = ((int)(elapsedTime * 1000)) / 1000.0;
	cout << "Time: " << elapsedTime << " seconds"
		<< endl;
	cout << "Input: "<< inputBytes << " bytes" << endl;
	cout << "Output: " << outputBytes << " bytes" << endl;


}


void Huffman::DecodeFile(string inputFile,string outputFile)
{

	auto startTime = chrono::high_resolution_clock::now();

	resetData();

	ifstream fin(inputFile,ios::binary);

	if (!fin)
	{
		cout << "Unable to open file"
			<< endl;

		return;
	}

	ofstream fout(outputFile,ios::binary);

	if (!fout)
	{
		cout << "Unable to create file"
			<< endl;

		fin.close();

		return;
	}

	readTreeBuilder(fin);

	rebuildTree();

	node* p = root;

	unsigned char c;

	while (fin.read((char*)&c, 1))
	{
		for (int bit = 7; bit >= 0; bit--)
		{
			// walk left on 0, right on 1

			if ((c >> bit) & 1)
			{
				p = p->right;
			}
			else
			{
				p = p->left;
			}

			if (p == NULL)
			{
				fin.close();

				fout.close();

				return;
			}

			if (p->left == NULL &&
				p->right == NULL)
			{
				fout.write((char*)&p->character,1);
				outputBytes++;
				p = root;
			}
		}
	}

	fin.close();

	fout.close();

	auto endTime = chrono::high_resolution_clock::now();
	double elapsedTime = chrono::duration<double>(endTime - startTime).count();
	elapsedTime = ((int)(elapsedTime * 1000)) / 1000.0;
	cout << "Time: " << elapsedTime << " seconds"
		<< endl;


}

void Huffman::EncodeFileWithTree(string inputFile,string treeFile,string outputFile)
{

	auto startTime = chrono::high_resolution_clock::now();


	resetData();

	ifstream ftree(treeFile,ios::binary);

	if (!ftree)
	{
		cout << "Unable to open tree file"
			<< endl;

		return;
	}

	readTreeBuilder(ftree);

	ftree.close();

	rebuildTree();

	if (root == NULL)
	{
		cout << "Invalid tree file"
			<< endl;

		return;
	}

	buildCodeTable(root, "");

	ifstream fin(inputFile,ios::binary);

	if (!fin)
	{
		cout << "Unable to open file"
			<< endl;

		return;
	}

	ofstream fout(outputFile,ios::binary);

	if (!fout)
	{
		cout << "Unable to create file"
			<< endl;

		return;
	}

	unsigned char outByte = 0;

	int bitCount = 0;

	unsigned char c;

	while (fin.read((char*)&c, 1))
	{
		string code = codeTable[c];

		for (int i = 0;i < (int)code.length();i++)
		{
			outByte = outByte << 1;

			if (code[i] == '1')
			{
				outByte = outByte | 1;
			}

			bitCount++;

			if (bitCount == 8)
			{
				fout.write((char*)&outByte,1);
				outputBytes++;
				outByte = 0;

				bitCount = 0;
			}
		}
	}

	if (bitCount > 0)
	{
		// leftalign the final partial byte

		outByte = outByte << (8 - bitCount);

		fout.write((char*)&outByte,1);
		outputBytes++;
	}

	fin.close();

	fout.close();

	auto endTime = chrono::high_resolution_clock::now();
	double elapsedTime = chrono::duration<double>(endTime - startTime).count();
	elapsedTime = ((int)(elapsedTime * 1000)) / 1000.0;
	cout << "Time: " << elapsedTime << " seconds"
		<< endl;


}