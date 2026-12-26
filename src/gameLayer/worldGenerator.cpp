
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

    dirtNoiseGenrator->SetSeed(seed++);
    stoneNoiseGenerator->SetSeed(seed++);

    dirtNoiseGenrator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
    dirtNoiseGenrator->SetFractalOctaves(1);
    dirtNoiseGenrator->SetFrequency(0.02);

    stoneNoiseGenerator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
    stoneNoiseGenerator->SetFractalOctaves(4);
    stoneNoiseGenerator->SetFrequency(0.01);

    float *dirtNoise = FastNoiseSIMD::GetEmptySet(w);
    float *stoneNoise = FastNoiseSIMD::GetEmptySet(w);

    dirtNoiseGenrator->FillNoiseSet(dirtNoise, 0, 0, 0, w, 1, 1);
    stoneNoiseGenerator->FillNoiseSet(stoneNoise, 0, 0, 0, w, 1, 1);

    for (int i = 0; i < w; i++)
	{
		dirtNoise[i] = (dirtNoise[i] + 1) / 2;
		stoneNoise[i] = (stoneNoise[i] + 1) / 2;

		//stoneNoise[i] = std::pow(stoneNoise[i], 2); //steeper mountains.
	}
    int dirtOffsetStart = -35;
    int dirtOffsetEnd = 35;

    int stoneHeightStart = 80;
    int stoneHeightEnd = 150;
    for (int x = 0; x < w; x++)
    {
        int stoneHeight = stoneHeightStart + (stoneHeightEnd - stoneHeightStart) * stoneNoise[x]; //125
        int dirtHeight = dirtOffsetStart + (dirtOffsetEnd - dirtOffsetStart) * dirtNoise[x];
        dirtHeight = stoneHeight - dirtHeight; //115
        for (int y = 0; y < h; y++)
        {
            Block b;
            if (y > dirtHeight) 
            {
                b.type = Block::dirt;
            }
            if (y == dirtHeight)
            {
                b.type = Block::grass;
            }
            if (y >= stoneHeight)
            {
                b.type = Block::stone;
            }

            gameMap.getBlocUnsafe(x, y) = b;
        }
    }

    FastNoiseSIMD::FreeNoiseSet(dirtNoise);
    FastNoiseSIMD::FreeNoiseSet(stoneNoise);
}