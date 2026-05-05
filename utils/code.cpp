// Source - https://stackoverflow.com/a
// Posted by arbboter, modified by community. See post 'Timeline' for change history
// Retrieved 2025-11-10, License - CC BY-SA 3.0

#include <conio.h>
#include <iostream>
using namespace std;

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77

int main()
{
    int c = 0;
    while (1)
    {
        c = 0;
        c = _getch();
        switch ((c = _getch()))
        {

        case KEY_UP:
            cout << endl
                 << "Up" << endl; // key up
            break;
        case KEY_DOWN:
            cout << endl
                 << "Down" << endl; // key down
            break;
        case KEY_LEFT:
            cout << endl
                 << "Left" << endl; // key left
            break;
        case KEY_RIGHT:
            cout << endl
                 << "Right" << endl; // key right
            break;
        case 'q':
            return 0;
        default:
            cout << endl
                 << c << endl; // not arrow
            break;
        }
    }

    return 0;
}
