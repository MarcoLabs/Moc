#pragma once

template<typename F>
struct Defer
{
	F func;

	~Defer()
	{
		func();
	}
};
