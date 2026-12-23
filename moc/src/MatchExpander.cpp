#include "MatchExpander.h"
#include "Utils/ScopeUtils.h"
#include "Utils/StringUtils.h"
#include <cstddef>
#include <format>
#include <string_view>

std::string MatchExpander::Expand(std::string_view fileContent)
{
	std::string parsedContent{};
	size_t pos = 0;

	while (true)
	{
		auto keywordIndex = utils::FindKeyword(fileContent, kKeyword, pos);
		if (keywordIndex == std::string_view::npos)
		{
			break;
		}

		size_t afterKeyword = keywordIndex + kKeyword.length();

		bool boundryBefore = (keywordIndex == 0 || ! utils::IsIdentChar(fileContent[keywordIndex - 1]));
		bool boundryAfter  = (afterKeyword >= fileContent.length() || ! utils::IsIdentChar(fileContent[afterKeyword]));
		if (! utils::IsInsideRegularCode(fileContent, keywordIndex) || ! boundryBefore || ! boundryAfter)
		{
			parsedContent.append(fileContent, pos, afterKeyword - pos);
			pos = afterKeyword;

			continue;
		}

		std::string matchValue = ExtractMatchValue(fileContent, afterKeyword);

		size_t matchValueOpen = fileContent.find("(", pos);
		size_t matchValueClose = utils::FindClosingBracket<'(', ')'>(fileContent, matchValueOpen);

		size_t matchOpen = fileContent.find('{', matchValueClose);
		if (matchOpen == std::string_view::npos)
		{
			std::cerr << "Error: match without opening bracket at offset " << keywordIndex << std::endl;
			std::exit(1);
		}

		size_t matchClose = utils::FindClosingBracket<'{', '}'>(fileContent, matchOpen);
		if (matchClose == std::string_view::npos)
		{
			std::cerr << "Error: match without closing bracket at offset " << keywordIndex << std::endl;
			std::exit(1);
		}

		parsedContent.append(fileContent, pos, keywordIndex - pos);
		parsedContent.append(ConstructMatchBody(fileContent, matchValue, matchOpen, matchClose));

		pos = matchClose + 1;
	}

	parsedContent.append(fileContent, pos, std::string_view::npos);

	return parsedContent;
}

std::string MatchExpander::ExtractMatchValue(std::string_view fileContent, size_t pos)
{
	size_t open = fileContent.find("(", pos);
	if (open == std::string_view::npos)
	{
		std::cerr << "Error: match without value at offset " << pos << std::endl;
		std::exit(1);
	}

	size_t close = utils::FindClosingBracket<'(', ')'>(fileContent, open);
	if (close == std::string_view::npos)
	{
		std::cerr << "Error: match without closing parenthesis at offset " << open << std::endl;
		std::exit(1);
	}
	
	return utils::Trim(fileContent.substr(open + 1, close - open - 1));
}

std::string MatchExpander::ConstructMatchBody(std::string_view fileContent, std::string_view matchValue, size_t matchOpen, size_t matchClose)
{
	std::string matchBody = "[&]() {\n";

	std::string_view region = fileContent.substr(0, matchClose);
	size_t pos = matchOpen + 1;

	while (true)
	{
		size_t caseIndex = utils::FindKeyword(region, "case", pos);
		if (caseIndex == std::string_view::npos)
		{
			break;
		}

		size_t afterCase = caseIndex + std::string_view("case").length();

		std::string caseValue = ExtractCaseValue(fileContent, afterCase);

		size_t caseEnd = 0;
		std::string caseBody = ExtractCaseBody(fileContent, afterCase, matchClose, &caseEnd);

		matchBody.append(std::format(R"(if (({}) == ({}))
{{
	{}
}})", matchValue, caseValue, caseBody));

		pos = caseEnd;
	}

	size_t defaultIndex = utils::FindKeyword(region, "default", pos);
	if (defaultIndex != std::string_view::npos)
	{
		size_t defaultEnd = 0;
		matchBody.append(ExtractCaseBody(fileContent, defaultIndex, matchClose, &defaultEnd));
	}

	matchBody += "}()\n";

	return matchBody;
}

std::string MatchExpander::ExtractCaseValue(std::string_view fileContent, size_t afterCase)
{
	size_t colonIndex = FindCaseColon(fileContent, afterCase);
	if (colonIndex == std::string_view::npos)
	{
		std::cerr << "Error: match case without value at offset " << afterCase << std::endl;
		std::exit(1);
	}

	return utils::Trim(fileContent.substr(afterCase, colonIndex - afterCase));
}

std::string MatchExpander::ExtractCaseBody(std::string_view fileContent, size_t afterCase, size_t matchClose, size_t* caseEnd)
{
	size_t colonIndex = FindCaseColon(fileContent, afterCase);
	if (colonIndex == std::string_view::npos)
	{
		std::cerr << "Error: match case without a colon at offset " << afterCase << std::endl;
		std::exit(1);
	}

	size_t bodyStart = colonIndex + 1;
	size_t firstChar = fileContent.find_first_not_of(" \t\r\n", bodyStart);

	if (firstChar != std::string_view::npos && firstChar < matchClose && fileContent[firstChar] == '{')
	{
		size_t blockClose = utils::FindClosingBracket<'{', '}'>(fileContent, firstChar);
		if (blockClose == std::string_view::npos)
		{
			std::cerr << "Error: match case without closing bracket at offset " << firstChar << std::endl;
			std::exit(1);
		}

		*caseEnd = blockClose + 1;
		return std::string(fileContent.substr(firstChar, *caseEnd - firstChar));
	}

	std::string_view region = fileContent.substr(0, matchClose);

	size_t returnIndex = utils::FindKeyword(region, "return", bodyStart);
	if (returnIndex == std::string_view::npos)
	{
		std::cerr << "Error: match case without a return at offset " << afterCase << std::endl;
		std::exit(1);
	}

	size_t semicolon = region.find(';', returnIndex);
	if (semicolon == std::string_view::npos)
	{
		std::cerr << "Error: match case return without semicolon at offset " << returnIndex << std::endl;
		std::exit(1);
	}

	*caseEnd = semicolon + 1;
	return std::string(fileContent.substr(bodyStart, *caseEnd - bodyStart));
}

size_t MatchExpander::FindCaseColon(std::string_view content, size_t pos)
{
	for (size_t i = pos; i < content.length(); i++)
	{
		if (content[i] != ':')
		{
			continue;
		}

		if (i + 1 < content.length() && content[i + 1] == ':')
		{
			i++;
			continue;
		}

		return i;
	}

	return std::string_view::npos;
}
