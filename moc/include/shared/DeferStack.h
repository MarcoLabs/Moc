#pragma once

#include <functional>
#include <stack>

class DeferStack
{
public:
	~DeferStack();

	void Push(std::function<void()> deferedFoo);

private:
	std::stack<std::function<void()>> m_deferStack{};
};
