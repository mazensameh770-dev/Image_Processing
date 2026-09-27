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

void Grayscale(Image &image) // First filter (Mazen)
{
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            unsigned int avg = 0;

            for (int k = 0; k < 3; ++k)
            {
                avg += image(i, j, k);
            }

            avg /= 3;

            image(i, j, 0) = avg;
            image(i, j, 1) = avg;
            image(i, j, 2) = avg;
        }
    }
}

void InvertFilter(Image &image) // Third filter (Moaz)
{
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < 3; ++k)
            {
                image(i, j, k) = 255 - image(i, j, k);
            }
        }
    }
}

void flipImage(Image &image) // Fifth filter (Mazen)
{
    for (int i = 0; i < image.width / 2; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < 3; ++k)
            {
                std::swap(image(i, j, k), image(image.width - i - 1, j, k));
            }
        }
    }
}

void DarkenLightenImage(Image &image)
{
    cout << "Choose the percentage of Brightness from -100 to 100: ";

    float percentage;
    cin >> percentage;

    percentage /= 100;

    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < 3; ++k)
            {
                unsigned int tester = image(i,j,k);
                if (percentage > 0)
                {
                    if (tester * (1+percentage) > 255)
                    {
                        image(i,j,k) = 255;
                    }
                    else
                    {
                        image(i,j,k)*= (1+percentage);
                    }
                }
                else
                {
                    image(i,j,k) = image(i,j,k) * percentage * -1;
                }
            }
        }
    }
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
            Grayscale(image);
            break;
        case 2:

            break;
        case 3:
            InvertFilter(image);
            break;
        case 4:

            break;
        case 5:
            flipImage(image);
            break;
        case 6:

            break;
        case 7:
            DarkenLightenImage(image);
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

    return 0;
}
