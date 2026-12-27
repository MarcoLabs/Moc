#include "Expanders/MatchExpander.h"
#include "Expander.h"
#include "Utils/ScopeUtils.h"
#include "Utils/StringUtils.h"
#include <algorithm>
#include <cstddef>
#include <format>
#include <string>
#include <string_view>

MatchExpander::MatchExpander(): Expander({}) {}

std::string MatchExpander::Execute(std::string_view fileContent, bool* requiresIncludes)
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

		size_t matchValueClose{};

		std::string matchValue = ExtractMatchValue(fileContent, afterKeyword, &matchValueClose);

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

std::string MatchExpander::ExtractMatchValue(std::string_view fileContent, size_t pos, size_t* matchValueClose)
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

	if (matchValueClose)
	{
		*matchValueClose = close;
	}

	return utils::Trim(fileContent.substr(open + 1, close - open - 1));
}

std::string MatchExpander::ConstructMatchBody(std::string_view fileContent, std::string_view matchValue, size_t matchOpen, size_t matchClose)
{
	std::string matchBody = "[&]() {\n";
	std::string defaultBody{};

	size_t label = FindCaseEnd(fileContent, matchOpen + 1, matchClose);

	while (label < matchClose)
	{
		size_t caseEnd = 0;

		if (fileContent.substr(label).starts_with("case"))
		{
			size_t afterCase = label + std::string_view("case").length();
			std::string caseValue = ExtractCaseValue(fileContent, afterCase);
			std::string caseBody  = ExtractCaseBody(fileContent, afterCase, matchClose, &caseEnd);

			matchBody.append(std::format("if (({}) == ({}))\n{{\n\t{}\n}}\n", matchValue, caseValue, caseBody));
		}
		else
		{
			defaultBody = ExtractCaseBody(fileContent, label, matchClose, &caseEnd);
		}

		label = caseEnd;
	}

	matchBody += defaultBody;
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
	*caseEnd = FindCaseEnd(fileContent, bodyStart, matchClose);
	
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

size_t MatchExpander::FindCaseEnd(std::string_view fileContent, size_t bodyStart, size_t matchClose)
{
	std::string_view region = fileContent.substr(0, matchClose);
	size_t pos = bodyStart;

	while (true)
	{
		size_t label = std::min({utils::FindKeyword(region, "case", pos), utils::FindKeyword(region, "default", pos), matchClose});
		size_t open = region.find("{", pos);
		while (open < label && ! utils::IsInsideRegularCode(region, open))
		{
			open = region.find("{", open + 1);
		}

		if (open >= label)
		{
			return label;
		}

		size_t close = utils::FindClosingBracket<'{', '}'>(region, open);

		pos = close + 1;
	}
}
