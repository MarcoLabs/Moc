#include "Globals.h"
#include <cstdint>
#include <random>

namespace
{
	std::random_device g_randomDevice{};

	uint32_t g_randomInt = g_randomDevice();
}

uint32_t globals::GetGobalRandomInt()
{
	return g_randomInt;
}
