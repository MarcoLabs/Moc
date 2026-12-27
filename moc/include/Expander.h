#pragma once

#include <span>
#include <string>
#include <string_view>

class Expander
{
public:
	virtual ~Expander() = default;

	std::string Expand(std::string_view fileContent);

protected:
	void InsertRequiredIncludes(std::string* parsedContent);

	virtual std::string Execute(std::string_view fileContent, bool* requiresIncludes) = 0;

	std::span<const std::string> m_requiredIncludes{};
};
