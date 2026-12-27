#pragma once

#define interface struct

namespace Marco
{
	template<typename T>
	struct MatchStub
	{
		MatchStub(const T&) {}
	};

	template<typename T, typename F>
	auto operator+(MatchStub<T>, F&& f)
	{
		return f();
	}
}

#define match(value) ::Marco::MatchStub{(value)} + [&]()

#define defer if (true)
