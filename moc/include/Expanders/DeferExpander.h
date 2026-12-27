#pragma once

#include "Expander.h"
#include <string_view>

class DeferExpander : public Expander
{
public:
	DeferExpander();

protected:
	std::string Execute(std::string_view fileContent, bool* requiresIncludes) override;
};
