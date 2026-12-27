#include "Expander.h"
#include <format>
#include <string>
#include <vector>

Expander::Expander(std::vector<std::string> requiredIncludes): m_requiredIncludes(std::move(requiredIncludes)) {}

std::string Expander::Expand(std::string_view fileContent)
{
	bool requiresIncludes = false;

	std::string parsedContent = this->Execute(fileContent, &requiresIncludes);

	if (requiresIncludes)
	{
		this->InsertRequiredIncludes(&parsedContent);
	}

	return parsedContent;
}

void Expander::InsertRequiredIncludes(std::string* parsedContent)
{
	for (const auto& requiredInclude : this->m_requiredIncludes)
	{
		parsedContent->insert(0, std::format("#include <moc//shared/{}>\n", requiredInclude));
	}
}
