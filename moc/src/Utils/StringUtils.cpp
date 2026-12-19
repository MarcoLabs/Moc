#include "Utils/StringUtils.h"

bool utils::IsIdentChar(char c)
{
	return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

std::string utils::Trim(std::string_view s)
{
	size_t a = s.find_first_not_of(" \t\r\n");
	if (a == std::string_view::npos) {
		return "";
	}
	size_t b = s.find_last_not_of(" \t\r\n");
	
	return std::string(s.substr(a, b - a + 1));
}
