#include "randomStuff.h"
#include <iostream>
#include <random>
#include <cstdint>

void foo()
{
    std::ranlux24_base rng( std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 100);
    int result = dist(rng);
    std::cout << result;
}


float getRandomFloat(std::ranlux24_base &rng, float min, float max)
{
    std::uniform_real_distribution<float> dist(min, max);
    return dist(rng);
}
int getRandomInt(std::ranlux24_base &rng, int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}
bool getRandomChance(std::ranlux24_base &rng, float chance)
{
    float dice = getRandomFloat(rng, 0.0, 1.0);
    return dice <= chance;
}



int getBlockVariation(int x, int y)
{
    uint32_t hash = static_cast<uint32_t>(x) * 73856093u
                  ^ static_cast<uint32_t>(y) * 19349663u;

    return hash % 4;
}