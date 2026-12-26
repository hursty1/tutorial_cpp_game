
#include <random>


#include <worldGenerator.h>
#include "randomStuff.h"
#include <FastNoiseSIMD.h>


float lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

void generateWorld(GameMap &gameMap, int seed)
{
    int w = 700;
    int h = 500;

    gameMap.create(w, h);
    std::ranlux24_base rng(seed++);

    std::unique_ptr<FastNoiseSIMD> dirtNoiseGenrator(FastNoiseSIMD::NewFastNoiseSIMD());
    std::unique_ptr<FastNoiseSIMD> stoneNoiseGenerator(FastNoiseSIMD::NewFastNoiseSIMD());
    std::unique_ptr<FastNoiseSIMD> regionNoiseGenerator(FastNoiseSIMD::NewFastNoiseSIMD());

    dirtNoiseGenrator->SetSeed(seed++);
    stoneNoiseGenerator->SetSeed(seed++);

    regionNoiseGenerator->SetSeed(seed++);

    dirtNoiseGenrator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
    dirtNoiseGenrator->SetFractalOctaves(1);
    dirtNoiseGenrator->SetFrequency(0.02);

    stoneNoiseGenerator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
    stoneNoiseGenerator->SetFractalOctaves(4);
    stoneNoiseGenerator->SetFrequency(0.01);

    regionNoiseGenerator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
    regionNoiseGenerator->SetFractalOctaves(1);
    regionNoiseGenerator->SetFrequency(0.003);

    float *dirtNoise = FastNoiseSIMD::GetEmptySet(w);
    float *stoneNoise = FastNoiseSIMD::GetEmptySet(w);
    float *regionNoise = FastNoiseSIMD::GetEmptySet(w);

    dirtNoiseGenrator->FillNoiseSet(dirtNoise, 0, 0, 0, w, 1, 1);
    stoneNoiseGenerator->FillNoiseSet(stoneNoise, 0, 0, 0, w, 1, 1);
    regionNoiseGenerator->FillNoiseSet(regionNoise, 0, 0, 0, w, 1, 1);

    for (int i = 0; i < w; i++)//normalize
	{
		dirtNoise[i] = (dirtNoise[i] + 1) / 2;
		stoneNoise[i] = (stoneNoise[i] + 1) / 2;

        dirtNoise[i] = std::pow(dirtNoise[i], 2);
		stoneNoise[i] = std::pow(stoneNoise[i], 2); //steeper mountains.
        float region = std::clamp(
            0.5f + regionNoise[i] * 2.0f,
            0.0f,
            1.0f
        ); //lock 0 - 1
        
        float strength = lerp(0.1f, 1.0f, region);

        stoneNoise[i] = lerp(0.5f, stoneNoise[i], strength);
        dirtNoise[i] = lerp(0.25f, dirtNoise[i], strength);
	}
    int dirtOffsetStart = 8;
    int dirtOffsetEnd = 28;

    int stoneHeightStart = 50;
    int stoneHeightEnd = 150;
    for (int x = 0; x < w; x++)
    {
        int stoneHeight = stoneHeightStart + (stoneHeightEnd - stoneHeightStart) * stoneNoise[x]; //125
        int dirtHeight = dirtOffsetStart + (dirtOffsetEnd - dirtOffsetStart) * dirtNoise[x];
        dirtHeight = stoneHeight - dirtHeight; //115
        for (int y = 0; y < h; y++)
        {
            Block b;
            if (y >= stoneHeight)
            {
                b.type = Block::stone;
            }
            else if (y == dirtHeight)
            {
                b.type = Block::grass;
            }
            else if (y > dirtHeight)
            {
                b.type = Block::dirt;
            }

            gameMap.getBlocUnsafe(x, y) = b;
        }
    }

    FastNoiseSIMD::FreeNoiseSet(dirtNoise);
    FastNoiseSIMD::FreeNoiseSet(stoneNoise);
    FastNoiseSIMD::FreeNoiseSet(regionNoise);
}