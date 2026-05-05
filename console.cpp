#include <iostream>
#include <vector>
#include <stdint.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <array>
#include <algorithm>
#include <conio.h>
#include <iomanip>
#include <chrono>

#include <Map.cpp>
#include <Player.cpp>
#include <fruit.cpp>

#define EMPTY_SQUARE 0x000000FF
#define FRUIT_SQUARE 0xFF0000FF
#define PLAYER_SQUARE 0xFF00FF00
#define PLAYER_STARTER_LENGTH 3
#define UP 0
#define DOWN 1
#define LEFT 3
#define RIGHT 4
#define MAP_WIDTH 16
#define MAP_HEIGHT 10
#define FRUIT_SPAWN_CYCLE_INTERVAL 12
#define FRUIT_DELETE_CYCLE_INTERVAL 20

#define DEFAULT_CYCLE_DELAY 500

class Game
{
public:
    Map map;
    Player player;
    vector<fruit> fruits;
    uint16_t fruitSpawnTimer;

    Game(uint8_t mapWidth, uint8_t mapHeight) : map(mapWidth, mapHeight), player(PLAYER_STARTER_LENGTH, 0, 0, 0, 0)
    {
        fruits.resize(0);
        fruitSpawnTimer = 0;
    }
    void spawnFruit();
    void removeFruit(vector<fruit>::iterator &it);
    void spawnPlayer();
    void movePlayer(uint8_t direction);
    void growPlayer();
    void cycle(uint8_t direction, bool &gameOver);
    void display();
};

void Game::spawnFruit()
{
    while (true)
    {
        // if (fruits.size() + player.length == MAP_HEIGHT * MAP_WIDTH)
        // {
        //     // avoid infinite loops when there's too many fruits
        //     return;
        // }

        fruit newFruit;
        newFruit.x = rand() % map.width;
        newFruit.y = rand() % map.height;

        if (map.grid[newFruit.y][newFruit.x] == EMPTY_SQUARE)
        {
            map.grid[newFruit.y][newFruit.x] = FRUIT_SQUARE;
            fruitSpawnTimer = FRUIT_SPAWN_CYCLE_INTERVAL;
            newFruit.timer = FRUIT_DELETE_CYCLE_INTERVAL;
            fruits.push_back(newFruit);
            break;
        }
    }
};

void Game::removeFruit(vector<fruit>::iterator &it)
{
    if (map.grid[it->y][it->x] == FRUIT_SQUARE)
    { // make sure we're not setting a snake square to empty square ( case when snake eats the fruit)
        map.grid[it->y][it->x] = EMPTY_SQUARE;
    }
    fruits.erase(it);
}

void Game::spawnPlayer()
{
    player.head_x_pos = map.width / 2;
    player.head_y_pos = map.height / 2;
    player.tail_x_pos = player.head_x_pos - PLAYER_STARTER_LENGTH + 1;
    player.tail_y_pos = player.head_y_pos;

    player.directions.resize(PLAYER_STARTER_LENGTH);

    player.directions.assign(PLAYER_STARTER_LENGTH, RIGHT);

    uint8_t x = player.tail_x_pos;
    uint8_t y = player.tail_y_pos;
    for (auto dir : player.directions)
    {
        map.grid[y][x] = PLAYER_SQUARE;
        switch (dir)
        {
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
        }
    }
}

void Game::movePlayer(uint8_t direction)
{
    uint8_t prevDirection = player.directions[0];
    // we check if the direction is allowed
    // the difference between opposite directions is 1
    int difference = (int)prevDirection - (int)direction;
    if (difference == 1 || difference == -1)
    {
        return;
    }

    player.directions[0] = direction;

    // update head then fill
    switch (direction)
    {
    case UP:
        player.head_y_pos--;
        break;

    case DOWN:
        player.head_y_pos++;
        break;

    case LEFT:
        player.head_x_pos--;
        break;

    case RIGHT:
        player.head_x_pos++;
        break;
    }

    // delete tail then update position
    map.grid[player.tail_y_pos][player.tail_x_pos] = EMPTY_SQUARE;
    // filling head must be done after deleting tail, this helps in the case where the head is chasing the tail
    map.grid[player.head_y_pos][player.head_x_pos] = PLAYER_SQUARE;
    switch (player.directions.back())
    {
    case UP:
        player.tail_y_pos--;
        break;

    case DOWN:
        player.tail_y_pos++;
        break;

    case LEFT:
        player.tail_x_pos--;
        break;

    case RIGHT:
        player.tail_x_pos++;
        break;
    }

    // insert new head directions, and shift directions table right
    // this makes it so that each player square takes the direction of the square ahead
    player.directions.insert(player.directions.begin(), direction);
    player.directions.pop_back();
}

void Game::growPlayer()
{
    uint8_t tailDirection = player.directions.back();

    switch (tailDirection)
    {
        // check with each case that snake doesn't grow beyond border
    case UP:
        if (player.tail_y_pos == map.height - 1)
        {
            if (player.tail_x_pos == map.width - 1)
            {
                // grow towards left
                player.tail_x_pos--;
                tailDirection = RIGHT;
            }
            else
            {
                // grow towards right
                player.tail_x_pos++;
                tailDirection = LEFT;
            }
        }
        else
        {
            // grow towards down
            player.tail_y_pos++;
        }
        break;

    case DOWN:
        if (player.tail_y_pos == 0)
        {
            if (player.tail_x_pos == map.width - 1)
            {
                // grow towards left
                player.tail_x_pos--;
                tailDirection = RIGHT;
            }
            else
            {
                // grow towards right
                player.tail_x_pos++;
                tailDirection = LEFT;
            }
        }
        else
        {
            player.tail_y_pos--;
        }
        break;

    case LEFT:
        if (player.tail_x_pos == map.width - 1)
        {
            if (player.tail_y_pos == MAP_HEIGHT - 1)
            {
                // grow towards up
                player.tail_y_pos--;
                tailDirection = DOWN;
            }
            else
            {
                // grow towards down
                player.tail_y_pos++;
                tailDirection = UP;
            }
        }
        else
        {
            player.tail_x_pos++;
        }
        break;

    case RIGHT:
        if (player.tail_x_pos == 0)
        {
            if (player.tail_y_pos == 0)
            {
                // grow towards down
                player.tail_y_pos++;
                tailDirection = UP;
            }
            else
            {
                // grow towards up
                player.tail_y_pos--;
                tailDirection = DOWN;
            }
        }
        else
        {
            player.tail_x_pos--;
        }
        break;
    }
    player.directions.push_back(tailDirection);
    player.length++;
    map.grid[player.tail_y_pos][player.tail_x_pos] = PLAYER_SQUARE;
}

void Game::cycle(uint8_t direction, bool &gameOver)
{
    uint8_t next_square_x;
    uint8_t next_square_y;

    switch (direction)
    {
    case UP:
        if (player.head_y_pos == 0)
        {
            gameOver = true;
            return;
        }
        next_square_x = player.head_x_pos;
        next_square_y = player.head_y_pos - 1;
        break;
    case DOWN:
        if (player.head_y_pos == map.height - 1)
        {
            gameOver = true;
            return;
        }
        next_square_x = player.head_x_pos;
        next_square_y = player.head_y_pos + 1;
        break;
    case LEFT:
        if (player.head_x_pos == 0)
        {
            gameOver = true;
            return;
        }
        next_square_x = player.head_x_pos - 1;
        next_square_y = player.head_y_pos;
        break;
    case RIGHT:
        if (player.head_x_pos == map.width - 1)
        {
            gameOver = true;
            return;
        }
        next_square_x = player.head_x_pos + 1;
        next_square_y = player.head_y_pos;
        break;
    }

    uint32_t nextSquareState = map.grid[next_square_y][next_square_x];
    if (nextSquareState == PLAYER_SQUARE)
    {
        // allow the player to chase the end of his tail
        if (next_square_x != player.tail_x_pos && next_square_y != player.tail_y_pos)
        {
            gameOver = true;
            return;
        }
    }
    movePlayer(direction);
    // check if snake ate fruit
    if (nextSquareState == FRUIT_SQUARE)
    {
        growPlayer();
        // delete eaten fruit from fruit list
        auto f = fruits.begin();
        while (f != fruits.end())
        {
            if (f->x = next_square_x && f->y == next_square_y)
            {
                removeFruit(f);
                break;
            }
            f++;
        }
    }

    // delete expired fruits
    for (auto f = fruits.begin(); f != fruits.end();)
    {
        if (f->timer == 0)
        {
            removeFruit(f);
        }
        else
        {
            f->timer--;
            f++;
        }
    }

    if (fruitSpawnTimer == 0)
    {
        spawnFruit();
        fruitSpawnTimer = FRUIT_SPAWN_CYCLE_INTERVAL;
    }
    else
    {
        fruitSpawnTimer--;
    }
}

void Game::display()
{
    std::cout << "\033[2J\033[1;1H";
    for (auto line : map.grid)
    {
        for (size_t square : line)
        {
            char c;
            switch (square)
            {
            case EMPTY_SQUARE:
                c = 'o';
                break;
            case PLAYER_SQUARE:
                c = (char)254;
                break;
            case FRUIT_SQUARE:
                c = 'f';
                break;
            }
            cout << setw(2) << c;
        }
        cout << endl;
    }
}
int main()
{
    Game game(MAP_WIDTH, MAP_HEIGHT);

    game.spawnPlayer();
    // game.growPlayer();

    game.display();

    // while (1)
    // {
    //     int dir;
    //     cout << "player head [" << (int)player.head_x_pos << ',' << (int)player.head_y_pos << ']' << endl;
    //     cout << "player tail [" << (int)player.tail_x_pos << ',' << (int)player.tail_y_pos << ']' << endl;
    //     cout << "directions: ";
    //     for (auto i : player.directions)
    //     {
    //         cout << (i == 0 ? "up" : (i == 1 ? "down" : (i == 3 ? "left" : "right"))) << " ";
    //     }

    //     cout << "\ndirection: ";
    //     cin >> dir;
    //     game.movePlayer(dir);
    //     game.display();
    // }

    int ch;
    bool gameOver = false;
    auto lastCycleTime = std::chrono::high_resolution_clock::now();
    float cycleDelay = DEFAULT_CYCLE_DELAY;
    int lastDirection = game.player.directions[0];
    while (!gameOver)
    {
        auto currentTime = std::chrono::high_resolution_clock::now();
        // ch = _getch(); // Get the first character/scan code
        if (kbhit())
        {
            ch = _getch();
            if (ch == 0 || ch == 224)
            {                  // Check for special key prefix
                ch = _getch(); // Get the actual key code
                switch (ch)
                {
                case 72:
                    // std::cout << "Up Arrow" << std::endl;
                    if (lastDirection != UP && lastDirection != DOWN)
                    {
                        game.cycle(UP, gameOver);
                        lastDirection = UP;
                        lastCycleTime = currentTime;
                        game.display();
                    }

                    break;
                case 80:
                    // std::cout << "Down Arrow" << std::endl;
                    if (lastDirection != DOWN && lastDirection != UP)
                    {
                        game.cycle(DOWN, gameOver);
                        lastDirection = DOWN;
                        lastCycleTime = currentTime;
                        game.display();
                    }

                    break;
                case 75:
                    // std::cout << "Left Arrow" << std::endl;
                    if (lastDirection != LEFT && lastDirection != RIGHT)
                    {
                        game.cycle(LEFT, gameOver);
                        lastDirection = LEFT;
                        lastCycleTime = currentTime;
                        game.display();
                    }

                    break;
                case 77:
                    // std::cout << "Right Arrow" << std::endl;
                    if (lastDirection != RIGHT && lastDirection != LEFT)
                    {
                        game.cycle(RIGHT, gameOver);
                        lastDirection = RIGHT;
                        lastCycleTime = currentTime;
                        game.display();
                    }
                    break;
                }
            }
            else if (ch == 'g')
            {
                game.growPlayer();
                game.display();
            }
            else if (ch == 'q' || ch == 'Q')
            {
                break; // Exit loop if 'q' is pressed
            }
        }

        float dt = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - lastCycleTime).count();
        if (dt > cycleDelay)
        {
            lastCycleTime = currentTime;
            game.cycle(lastDirection, gameOver);
            game.display();
        }
    }

    return 0;
}