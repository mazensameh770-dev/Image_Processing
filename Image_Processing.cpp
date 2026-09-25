#include <iostream>
using namespace std;
#include "Image_Class.h"

void printMenu()
{
    cout << "\n1) Grayscale\n";
    cout << "2) Black and White\n";
    cout << "3) Invert Filter\n";
    cout << "4) Add Frame\n";
    cout << "5) Flip Image\n";
    cout << "6) Rotate Image\n";
    cout << "7) Darken/Lighten Image\n";
    cout << "8) Resize Image\n";
    cout << "9) Save Image\n";
    cout << "0) Exit\n";
    cout << "Enter your choice: ";
}

int main()
{
    string filename;
    cout << "Enter image filename to load: ";
    cin >> filename;

    Image image(filename);
    int choice;
    bool running = true;

    while (running)
    {
        printMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:

            break;
        case 2:

            break;
        case 3:
            for (int i = 0; i < image.width; ++i)
            {
                for (int j = 0; j < image.height; ++j)
                {
                    for (int k = 0; k < 3; ++k)
                    {
                        image(i,j,k) = 255 - image(i,j,k);
                    }
                }
            }
            break;
        case 4:

            break;
        case 5:

            break;
        case 6:

            break;
        case 7:

            break;
        case 8:

            break;
        case 9:
            cout << "Enter filename to save: ";
            cin >> filename;
            image.saveImage(filename);
            break;
        case 0:
            running = false;
            break;
        default:
            cout << "Invalid choice\n";
        }
    }

    return 0;}
