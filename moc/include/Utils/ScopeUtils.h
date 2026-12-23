#pragma once

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string_view>

namespace utils
{
	bool IsInsideRegularCode(std::string_view fileContent, size_t pos);
	
	template<char openingBracket, char closingBracket>
	static std::size_t FindClosingBracket(std::string_view fileContent, size_t openingBracketIndex)
	{
		size_t depth = 0;
		size_t pos = openingBracketIndex;
	
		static constexpr char brackets[] = {openingBracket, closingBracket, '\0'};
		
		while ((pos = fileContent.find_first_of(brackets, pos)) != std::string_view::npos)
		{
			if (! IsInsideRegularCode(fileContent, pos))
			{
				pos++;

				continue;
			}
			
			if (fileContent[pos] == openingBracket)
			{
				depth++;
			}
			else
			{
				depth--;
	
				if (depth == 0)
				{
					return pos;
				}
			}
	
			pos++;
		}
	
		std::cerr << "Missing closing bracket for block opened at offset " << openingBracketIndex << std::endl;
		std::exit(1);
	}
}
