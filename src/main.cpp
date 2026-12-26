#include <print>
#include <string>

interface IAnimal;

enum class Number
{
	One,
	Two,
	Three
};

int main()
{
	Number number = Number::One;

	std::string result = match(number)
	{
		case Number::One: {
			std::println("Blocked");
			
			// return "One";
		};
		case Number::Two: return "two";
		case Number::Three: return "three";
	};

	std::println("{}", result);

	return 0;
}
