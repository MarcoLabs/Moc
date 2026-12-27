#include "Utils/StringUtils.h"
#include "Utils/ScopeUtils.h"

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

size_t utils::FindKeyword(std::string_view content, std::string_view keyword, size_t pos, size_t count)
{
	size_t basePos = pos;
	while (true)
	{
		if (pos - basePos >= count)
		{
			return std::string_view::npos;
		}
		
		size_t index = content.find(keyword, pos);
		if (index == std::string_view::npos)
		{
			return std::string_view::npos;
		}

		size_t after = index + keyword.length();

		bool boundryBefore = (index == 0 || ! utils::IsIdentChar(content[index - 1]));
		bool boundryAfter  = (after >= content.length() || ! utils::IsIdentChar(content[after]));
		if (boundryBefore && boundryAfter && utils::IsInsideRegularCode(content, index))
		{
			return index;
		}

		pos = after;
	}
}
