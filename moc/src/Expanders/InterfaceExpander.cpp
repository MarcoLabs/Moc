#include "Expanders/InterfaceExpander.h"
#include "Expander.h"
#include "Utils/ScopeUtils.h"
#include "Utils/StringUtils.h"
#include <cstdlib>
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

InterfaceExpander::InterfaceExpander(): Expander({}) {}

std::string InterfaceExpander::Execute(std::string_view fileContent, bool* requiresIncludes)
{
	std::string parsedContent = "";
	size_t pos = 0;

	while (true)
	{
		auto keywordIndex = utils::FindKeyword(fileContent, kKeyword, pos);
		if (keywordIndex == std::string_view::npos)
		{
			break;
		}

		if (! utils::IsInsideRegularCode(fileContent, keywordIndex))
		{
			continue;
		}

		size_t afterKeyword = keywordIndex + kKeyword.length();

		
		bool boundryBefore = (keywordIndex == 0 || ! utils::IsIdentChar(fileContent[keywordIndex - 1]));
		bool boundryAfter  = (afterKeyword >= fileContent.length() || ! utils::IsIdentChar(fileContent[afterKeyword]));
		if (! boundryBefore || ! boundryAfter)
		{
			parsedContent.append(fileContent, pos, afterKeyword - pos);
			pos = afterKeyword;

			continue;
		}

		if (IsForwardDeclaration(fileContent, keywordIndex))
		{
			size_t colonPos = fileContent.find(";", keywordIndex);
			
			std::string name = utils::Trim(fileContent.substr(keywordIndex + kKeyword.length(), colonPos - keywordIndex - kKeyword.length()));

			parsedContent.append(fileContent, pos, keywordIndex - pos);
			parsedContent += std::format("class {};", name);
			
			pos = colonPos;
			
			continue;
		}

		size_t open  = fileContent.find("{", keywordIndex);
		if (open == std::string_view::npos)
		{
			std::cerr << "Error: interface without body at offset " << keywordIndex << std::endl;
			std::exit(1);
		}

		size_t close = utils::FindClosingBracket<'{', '}'>(fileContent, open);

		std::string name = utils::Trim(fileContent.substr(keywordIndex + kKeyword.length(), open - keywordIndex - kKeyword.length()));

		parsedContent.append(fileContent, pos, keywordIndex - pos);

		parsedContent += ConstructClass(name, fileContent.substr(open + 1, close - open - 1));
		pos = close + 1;
	}

	parsedContent.append(fileContent, pos, std::string_view::npos);
	
	return parsedContent;
}

std::string InterfaceExpander::ConstructClass(std::string_view interfaceName, std::string_view interfaceBody)
{
	std::string classBody = std::format(R"(class {0}
{{
public:
	virtual ~{0}() = default;
)", interfaceName);

	
	std::stringstream interfaceBodyStream{std::string(interfaceBody)};

	std::string decl{};
	while (std::getline(interfaceBodyStream, decl, ';'))
	{
		decl = utils::Trim(decl);

		if (IsMethod(decl))
		{
			classBody += std::format("virtual {} = 0;\n", decl);
		}
		else
		{
			classBody += std::format("{};\n", decl);
		}
	}

	classBody += "};\n";

	return classBody;
}

bool InterfaceExpander::IsMethod(std::string_view decl)
{
	int angle = 0;
	for (auto c : decl)
	{
		if (c == '<')
		{
			angle++;
		}
		else if (c == '>')
		{
			angle--;
		}
		else if (angle == 0 && c == '(')
		{
			return true;
		}
		else if (angle == 0 && (c == '=' || c == '{'))
		{
			return false;
		}
	}

	return false;
}

bool InterfaceExpander::IsForwardDeclaration(std::string_view fileContent, size_t interfacePos)
{
	size_t beginPos = fileContent.find_first_of(";{", interfacePos);
	if (beginPos == std::string_view::npos)
	{
		std::cerr << "Could not find opening bracket or forward declaration of interface at offset " << interfacePos << std::endl;
		std::exit(1);
	}

	if (fileContent[beginPos] == ';')
	{
		return true;
	}
	else if (fileContent[beginPos] == '{')
	{
		return false;
	}

	std::cerr << "Could not find opening bracket or forward declaration of interface at offset " << interfacePos << std::endl;
	std::exit(1);
}
