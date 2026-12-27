#pragma once

#include "Expander.h"
#include <cstddef>
#include <string>
#include <string_view>

class MatchExpander : public Expander
{
public:
	MatchExpander();

protected:
	std::string Execute(std::string_view fileContent, bool* requiresIncludes) override;

private:
	static std::string ExtractMatchValue(std::string_view fileContent, size_t pos, size_t* matchValueClose);
	static std::string ConstructMatchBody(std::string_view fileContent, std::string_view matchValue, size_t matchOpen, size_t matchClose);

	static std::string ExtractCaseValue(std::string_view fileContent, size_t afterCase);
	static std::string ExtractCaseBody(std::string_view fileContent, size_t afterCase, size_t matchClose, size_t* caseEnd);

	static size_t FindCaseColon(std::string_view content, size_t pos);
	static size_t FindCaseEnd(std::string_view fileContent, size_t bodyStart, size_t matchClose);
	
	static constexpr std::string_view kKeyword = "match";
};
