#include <iostream>
#include <conio.h> // For _getch()

int main()
{
    std::cout << "Press arrow keys (or 'q' to quit):" << std::endl;
    int ch;
    while (true)
    {
        ch = getch(); // Get the first character/scan code
        if (ch == 0 || ch == 224)
        {                 // Check for special key prefix
            ch = getch(); // Get the actual key code
            switch (ch)
            {
            case 72:
                std::cout << "Up Arrow" << std::endl;
                break;
            case 80:
                std::cout << "Down Arrow" << std::endl;
                break;
            case 75:
                std::cout << "Left Arrow" << std::endl;
                break;
            case 77:
                std::cout << "Right Arrow" << std::endl;
                break;
            default:
                std::cout << "Other special key: " << ch << std::endl;
                break;
            }
        }
        else if (ch == 'q' || ch == 'Q')
        {
            break; // Exit loop if 'q' is pressed
        }
        else
        {
            std::cout << "Regular key: " << static_cast<char>(ch) << std::endl;
        }
    }
    return 0;
}