#include "Expander.h"
#include <format>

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
		parsedContent->insert(0, std::format("#include <moc/shared/{}", requiredInclude));
	}
}
