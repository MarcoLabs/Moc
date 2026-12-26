#include <iostream>
#include <print>
#include <string>

int main()
{
	std::string s{};

	std::println("Give sample string:");
	std::cin >> s;

	int i = match (s)
	{
		case "1":
			return 1;
		case "2":
			return 2;
		case "3":
			std::println("3");
			return 3;
		default:
			return 0;
		case "4":
			return 4;
	};

	std::println("i after first match: {}", i);

	std::println("Starting empty match...");
	match (i)
	{

	};
	std::println("After empty match");

	std::println("Match as a regular switch statement");
	match (i)
	{
		case 1:
			std::println("i is 1");
		case 2: {
			std::println("i is 2 and");
		}
		{
			std::println("i is 2");
		}
	};
}
