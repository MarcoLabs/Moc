#include "shared/DeferStack.h"

DeferStack::~DeferStack()
{
	while (! this->m_deferStack.empty())
	{
		auto& foo = this->m_deferStack.top();

		foo();

		this->m_deferStack.pop();
	}
}

void DeferStack::Push(std::function<void()> deferedFoo)
{
	this->m_deferStack.push(std::move(deferedFoo));
}
