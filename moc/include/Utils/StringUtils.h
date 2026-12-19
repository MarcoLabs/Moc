#pragma once

#include <string>
#include <string_view>

namespace utils
{
	bool IsIdentChar(char c);
	std::string Trim(std::string_view s);
}
