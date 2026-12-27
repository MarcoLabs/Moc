#pragma once

#include "Expander.h"
#include <string_view>

class DeferExpander : public Expander
{
public:
	DeferExpander();

protected:
	std::string Execute(std::string_view fileContent, bool* requiresIncludes) override;

private:
	static std::string ExtractDeferBody(std::string_view fileContent, size_t afterKeyword, size_t* bodyEnd);
	
	static constexpr std::string_view kKeyword = "defer";

	size_t m_deferCount;
};
