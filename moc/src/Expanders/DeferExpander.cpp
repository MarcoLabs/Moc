#include "Expanders/DeferExpander.h"
#include "Expander.h"

DeferExpander::DeferExpander(): Expander({"DeferStack.h"}) {}

std::string DeferExpander::Execute(std::string_view fileContent, bool* requiresIncludes)
{
	return "";
}
