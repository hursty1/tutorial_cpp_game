#pragma once
#include <random>

void foo();

float getRandomFloat(std::ranlux24_base &rng, float min, float max);
int getRandomInt(std::ranlux24_base &rng, int min, int max);
bool getRandomChance(std::ranlux24_base &rng, float chance);
int getBlockVariation(int x, int y);