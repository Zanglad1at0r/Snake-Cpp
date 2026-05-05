#include <iostream>
#include <cstdint>
#include <chrono>

#include "Game.cpp"
#include "Platform.cpp"

#define MAP_WIDTH 16
#define MAP_HEIGHT 10
#define DEFAULT_CYCLE_DELAY 300

int main()
{
    Platform platform("SNAKE", MAP_WIDTH * 30, MAP_HEIGHT * 30, MAP_WIDTH, MAP_HEIGHT);
    Game game(MAP_WIDTH, MAP_HEIGHT);

    game.spawnPlayer();
    unsigned int cycleDelay = DEFAULT_CYCLE_DELAY;

    int videoPitch = sizeof(game.map.grid[0][0]) * MAP_WIDTH;

    uint8_t direction = game.player.directions[0];
    bool gameOver = false;
    auto lastCycleTime = std::chrono::high_resolution_clock::now();

    while (!gameOver)
    {
        uint8_t newDirection;
        int oldSize = game.player.length;
        auto currentTime = std::chrono::high_resolution_clock::now();

        bool quit = platform.ProcessInput(newDirection);
        if (!quit)
        {
            int difference = (int)newDirection - (int)direction;
            if (difference != 1 && difference != -1 && difference != 0)
            {
                game.cycle(newDirection, gameOver);
                direction = newDirection;
                lastCycleTime = currentTime;
            }
        }
        else
        {
            break;
        }

        float dt = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - lastCycleTime).count();
        if (dt > cycleDelay)
        {
            lastCycleTime = currentTime;

            game.cycle(direction, gameOver);
        }
        // flatten grid
        vector<uint32_t> flatGrid;
        flatGrid.resize(0);
        for (auto row : game.map.grid)
        {
            flatGrid.insert(flatGrid.end(), row.begin(), row.end());
        }

        if (game.player.length > oldSize)
        {
            oldSize = game.player.length;
            platform.PlaySound();
        }
        for (auto row : game.map.grid)
        {
            platform.Update(flatGrid.data(), videoPitch);
        }
    }
    platform.GameOverScreen();

    return 0;
}