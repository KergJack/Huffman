// This class implements the huffman tree and the user can enter files into that will be  
// sorted to be compressed without losing any of its internal componants which you can compare
// this entire program is directly through command prompt and running here will do nothing but show commands
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      October 4, 2026


#include "Huffman.h"

#include <iostream>
#include <string>

using namespace std;

string getArg(int argc,char* argv[],string name)
{
	string prefix = name + ":";

	for (int i = 1; i < argc; i++)
	{
		string arg = argv[i];

		if (arg.compare(0,prefix.length(),prefix) == 0)
		{
			return arg.substr(prefix.length());
		}
	}

	return "";
}

int main(int argc,char* argv[])
{
	Huffman huff;

	if (argc < 2)
	{
		cout << "No operation specified"
			<< endl;

		huff.DisplayHelp();

		return 0;
	}

	string command = argv[1];

	if (command == "-h" ||
		command == "-?" ||
		command == "-help")
	{
		huff.DisplayHelp();

		return 0;
	}

	if (command == "-me")
	{
		string inputFile = getArg(argc,argv,"-i");

		if (inputFile == "")
		{
			cout << "Missing -i:file"
				<< endl;

			return 0;
		}

		string outputFile = getArg(argc,argv,"-o");

		if (outputFile == "")
		{
			outputFile =
				inputFile + ".huf";
		}

		huff.EncodeFile(inputFile,outputFile);

		return 0;
	}

	if (command == "-md")
	{
		string inputFile = getArg(argc,argv,"-i");

		if (inputFile == "")
		{
			cout << "Missing -i:file"
				<< endl;

			return 0;
		}

		string outputFile = getArg(argc,argv,"-o");

		if (outputFile == "")
		{
			cout << "Missing -o:file"
				<< endl;

			return 0;
		}

		huff.DecodeFile(inputFile,outputFile);

		return 0;
	}

	if (command == "-mt")
	{
		string inputFile = getArg(argc,argv,"-i");

		if (inputFile == "")
		{
			cout << "Missing -i:file"
				<< endl;

			return 0;
		}

		string outputFile = getArg(argc,argv,"-o");

		if (outputFile == "")
		{
			outputFile = inputFile + ".tree";
		}

		huff.MakeTreeBuilder(inputFile,outputFile);

		return 0;
	}

	if (command == "-met")
	{
		string inputFile = getArg(argc,argv,"-i");

		if (inputFile == "")
		{
			cout << "Missing -i:file"
				<< endl;

			return 0;
		}

		string treeFile = getArg(argc,argv,"-t");

		if (treeFile == "")
		{
			cout << "Missing -t:file"
				<< endl;

			return 0;
		}

		string outputFile = getArg(argc,argv,"-o");

		if (outputFile == "")
		{
			outputFile = inputFile + ".huf";
		}

		huff.EncodeFileWithTree(inputFile,treeFile,outputFile);

		return 0;
	}

	cout << "Unknown operation: "
		<< command
		<< endl;

	huff.DisplayHelp();

	return 0;
}
