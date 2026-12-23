#include "InterfaceExpander.h"
#include "MatchExpander.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, const char** argv)
{
	if (argc != 3)
	{
		std::cerr << "Usage: mocc <input> <output>" << std::endl;

		return 1;
	}

	std::ifstream inFile(argv[1]);
	if (! inFile.is_open())
	{
		std::cerr << "Error: cannot open " << argv[1] << std::endl;

		return 1;
	}

	std::stringstream buf{};
	buf << inFile.rdbuf();

	std::ofstream outFile(argv[2]);
	if (! outFile.is_open())
	{
		std::cerr << "Error: cannot write " << argv[2] << std::endl;

		return 1;
	}

	std::string finalOutput = buf.str();

	InterfaceExpander interfaceExpander{};
	finalOutput = interfaceExpander.Expand(finalOutput);

	MatchExpander matchExpander{};
	finalOutput = matchExpander.Expand(finalOutput);

	outFile << finalOutput;

	inFile.close();
	outFile.close();

	return 0;
}
