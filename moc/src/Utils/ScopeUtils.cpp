#include "Utils/ScopeUtils.h"
#include <algorithm>
#include <cstdlib>

namespace
{
	enum class State
	{
		Code,
		LineComment,
		BlockComment,
		String,
		Char
	};
}

bool utils::IsInsideComment(std::string_view fileContent, size_t pos)
{
	State state = State::Code;
	size_t end = std::min(pos, fileContent.length());

	for (size_t i = 0; i < end; i++)
	{
		char c = fileContent[i];
		char next = i + 1 < fileContent.length() ? fileContent[i + 1] : '\0';

		switch (state)
		{
			case State::Code:
				if (c == '/' && next == '/')
				{
					state = State::LineComment;
					i++;
				}
				else if (c == '/' && next == '*')
				{
					state = State::BlockComment;
					i++;
				}
				else if (c == '"')
				{
					state = State::String;
				}
				else if (c == '\'')
				{
					state = State::Char;
				}

				break;

			case State::LineComment:
				if (c == '\n')
				{
					state = State::Code;
				}

				break;

			case State::BlockComment:
				if (c == '*' && next == '/')
				{
					state = State::Code;
					i++;
				}

				break;

			case State::String:
				if (c == '\\')
				{
					i++;
				}
				else if (c == '"')
				{
					state = State::Code;
				}

				break;

			case State::Char:
				if (c == '\\')
				{
					i++;
				}
				else if (c == '\'')
				{
					state = State::Code;
				}

				break;
		}
	}

	return state == State::LineComment || state == State::BlockComment;
}
