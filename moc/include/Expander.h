#pragma once

#include <string>
#include <string_view>
#include <vector>

class Expander
{
public:
	Expander(std::vector<std::string> requiredIncludes);
	
	virtual ~Expander() = default;

	std::string Expand(std::string_view fileContent);

protected:
	void InsertRequiredIncludes(std::string* parsedContent);

	virtual std::string Execute(std::string_view fileContent, bool* requiresIncludes) = 0;

	std::vector<std::string> m_requiredIncludes;
};
