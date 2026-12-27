#pragma once

#include "Expander.h"
#include <string>
#include <string_view>

class InterfaceExpander : public Expander
{
public:
	InterfaceExpander();
	
protected:
	std::string Execute(std::string_view fileContent, bool* requiresIncludes) override;

private:
	static std::string ConstructClass(std::string_view interfaceName, std::string_view interfaceBody);

	static bool IsMethod(std::string_view decl);

	static bool IsForwardDeclaration(std::string_view fileContent, size_t interfacePos);
	
	static constexpr std::string_view kKeyword = "interface";
};
