#include <print>

int main()
{
	defer std::println("Hello1");
	defer std::println("Hello2");
	defer std::println("Hello3");

	defer {
		std::println("Defer inside a block");
	}
}
