#pragma once

#include <string>
#include <string_view>

namespace utils
{
	bool IsIdentChar(char c);
	std::string Trim(std::string_view s);

	size_t FindKeyword(std::string_view content, std::string_view keyword, size_t pos, size_t count = std::string_view::npos);
}
