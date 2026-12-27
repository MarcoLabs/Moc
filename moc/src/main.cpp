#include "Expander.h"
#include "Expanders/DeferExpander.h"
#include "Expanders/InterfaceExpander.h"
#include "Expanders/MatchExpander.h"
#include <fstream>
#include <iostream>
#include <memory>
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

	std::unique_ptr<Expander> expander = std::make_unique<InterfaceExpander>();
	finalOutput = expander->Expand(finalOutput);

	expander = std::make_unique<MatchExpander>();
	finalOutput = expander->Expand(finalOutput);

	expander = std::make_unique<DeferExpander>();
	finalOutput = expander->Expand(finalOutput);

	outFile << finalOutput;

	inFile.close();
	outFile.close();

	return 0;
}
