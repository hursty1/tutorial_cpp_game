
#include <random>


#include <worldGenerator.h>
#include "randomStuff.h"


void generateWorld(GameMap &gameMap, int seed)
{
    int w = 100;
    int h = 100;

    gameMap.create(w, h);
    std::ranlux24_base rng(seed);

    int dirtSize = 30;
    int stoneSize = 50;

    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            Block b;
            if (y < h - (dirtSize + stoneSize))
            {
                b.type = Block::air;
            }
            else 
            if ( y == h - (dirtSize + stoneSize))
            {
                b.type = Block::grass;
            }
            else
            if (y < h - stoneSize)
            {
                b.type = Block::dirt;
            }

            else
            {
                if (getRandomChance(rng, 0.1))
                {
                    b.type = Block::gold;
                } else
                {
                    b.type = Block::stone;
                }
            }

            gameMap.getBlocUnsafe(x, y) = b;
        }
    }
}