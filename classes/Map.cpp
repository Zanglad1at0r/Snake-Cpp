#include <iostream>
#include <vector>
#include <stdint.h>
#include <cstdlib>
#include <ctime>

#define EMPTY_SQUARE 0x000000FF

using namespace std;

class Map
{
public:
    uint8_t width;
    uint8_t height;
    vector<vector<uint32_t>> grid;

    Map(uint8_t w, uint8_t h);
};

Map::Map(uint8_t w, uint8_t h)
{
    width = w;
    height = h;
    grid.resize(h);
    for (int i = 0; i < h; i++)
    {
        grid[i].resize(w);
        grid[i].assign(w, EMPTY_SQUARE);
    }
}
