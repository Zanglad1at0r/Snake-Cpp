#include <cstdint>
#include <vector>

class Player
{
public:
    uint16_t length;
    uint8_t head_x_pos;
    uint8_t head_y_pos;

    uint8_t tail_x_pos;
    uint8_t tail_y_pos;

    std::vector<uint8_t> directions;
    // direction of each snake square, last element is direction of tail

    Player(uint16_t l, uint8_t head_x, uint8_t head_y, uint8_t tail_x, uint8_t tail_y);
};

Player::Player(uint16_t l, uint8_t head_x, uint8_t head_y, uint8_t tail_x, uint8_t tail_y)
{
    length = l;
    head_x_pos = head_x;
    head_y_pos = head_y;
    tail_x_pos = tail_x;
    tail_y_pos = tail_y;
}