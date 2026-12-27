#include "Expanders/DeferExpander.h"
#include "Expander.h"
#include "Globals.h"
#include "Utils/ScopeUtils.h"
#include "Utils/StringUtils.h"
#include <cctype>
#include <cstdlib>
#include <format>
#include <iostream>
#include <string>
#include <string_view>

DeferExpander::DeferExpander(): Expander({"Defer.h"}), m_deferCount{0} {}

std::string DeferExpander::Execute(std::string_view fileContent, bool* requiresIncludes)
{
	std::string parsedContent{};
	size_t pos = 0;

	while (true)
	{
		size_t keywordIndex = utils::FindKeyword(fileContent, kKeyword, pos);
		if (keywordIndex == std::string_view::npos)
		{
			break;
		}

		size_t bodyEnd = 0;

		std::string deferBody = ExtractDeferBody(fileContent, keywordIndex + kKeyword.length(), &bodyEnd);
		deferBody = this->Execute("{" + deferBody + "}", nullptr);

		parsedContent.append(fileContent, pos, keywordIndex - pos);

		std::string variableName = std::format("defer{}_{}", this->m_deferCount++, globals::GetGobalRandomInt());
		
		parsedContent += std::format("Defer {}{{[&]()\n{}}};", variableName, deferBody);

		if (requiresIncludes)
		{
			*requiresIncludes = true;
		}

		pos = bodyEnd;
	}

	parsedContent.append(fileContent, pos, std::string_view::npos);

	return parsedContent;
}

std::string DeferExpander::ExtractDeferBody(std::string_view fileContent, size_t afterKeyword, size_t* bodyEnd)
{
	size_t bodyStart = afterKeyword;
	while (bodyStart < fileContent.length() && (std::isspace(static_cast<unsigned char>(fileContent[bodyStart])) || ! utils::IsInsideRegularCode(fileContent, bodyStart)))
	{
		bodyStart++;
	}

	if (bodyStart == fileContent.length())
	{
		std::cerr << "No body found for defer at offset " << afterKeyword << '\n';
		std::exit(1);
	}

	if (fileContent[bodyStart] == '{')
	{
		*bodyEnd = utils::FindClosingBracket<'{', '}'>(fileContent, bodyStart) + 1;
		

		return std::string{fileContent.substr(bodyStart + 1, *bodyEnd - bodyStart - 2)};
	}

	size_t wordEnd = bodyStart;
	while (wordEnd < fileContent.length() && (std::isalnum(static_cast<unsigned char>(fileContent[wordEnd])) || fileContent[wordEnd] == '_'))
	{
		wordEnd++;
	}

	std::string_view word = fileContent.substr(bodyStart, wordEnd - bodyStart);
	if (word == "if" || word == "while" || word == "for" || word == "switch" || word == "do" || word == "try")
	{
		std::cerr << "defer " << word << " needs to be placed inside of a { } block, at offset " << afterKeyword << '\n';
		std::exit(1);
	}

	int depth = 0;
	for (size_t i = bodyStart; i < fileContent.length() && depth >= 0; i++)
	{
		if (! utils::IsInsideRegularCode(fileContent, i))
		{
			continue;
		}

		char c = fileContent[i];
		if (c == '(' || c == '[' || c == '{')
		{
			depth++;
		}
		else if (c == ')' || c == ']' || c == '}')
		{
			depth--;
		}
		else if (c == ';' && depth == 0)
		{
			*bodyEnd = i + 1;
			return std::string{fileContent.substr(bodyStart, *bodyEnd - bodyStart)};
		}
	}

	std::cerr << "Invalid defer body at offset " << afterKeyword << '\n';
	std::exit(1);
}
