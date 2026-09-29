#include <iostream>
#include <utility>
#include <algorithm>
#include <string>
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
    cout << "9) Merge Image\n";
    cout << "10) Detect Image Edges\n";
    cout << "11) Crop Image\n";
    cout << "12) Blur Image\n";
    cout << "13) Wano sunlight fix Image\n";
    cout << "14) Olt Tv Image\n";
    cout << "15) Purple Tint Image\n";
    cout << "16) Infrared photography Image\n";
    cout << "17) Save Image\n";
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

void Frame() // 4th filter
{
    if (!currentImage)
    {
        cout << "No image loaded!\n";
        return;
    }

    int R, G, B;
    cout << "Enter Red value: ";
    cin >> R;
    cout << "Enter Green value: ";
    cin >> G;
    cout << "Enter Blue value: ";
    cin >> B;

    int border = 100;
    Image framed(currentImage->width + 2 * border, currentImage->height + 2 * border);

    for (int x = 0; x < framed.width; x++)
    {
        for (int y = 0; y < framed.height; y++)
        {
            framed(x, y, 0) = R;
            framed(x, y, 1) = G;
            framed(x, y, 2) = B;
        }
    }

    for (int x = 0; x < currentImage->width; x++)
    {
        for (int y = 0; y < currentImage->height; y++)
        {
            for (int c = 0; c < currentImage->channels; c++)
                framed(x + border, y + border, c) = (*currentImage)(x, y, c);
        }
    }

    *currentImage = framed;
    cout << "Frame filter applied!\n";
}

void flipImage(Image &image) // Fifth filter (Mazen)
{
    cout << "Choose Flip Direction:\n";
    cout << "1) Horizontal Flip\n";
    cout << "2) Vertical Flip\n";
    cout << "Enter choice: ";
    int choice;
    cin >> choice;

    if (choice == 1) // Horizontal Flip <بالعرض>
    {
        for (int i = 0; i < image.width / 2; ++i)
        {
            for (int j = 0; j < image.height; ++j)
            {
                for (int k = 0; k < 3; ++k)
                {
                    swap(image(i, j, k), image(image.width - i - 1, j, k));
                }
            }
        }
    }
    else if (choice == 2) // Vertical Flip <بالطول>
    {
        for (int i = 0; i < image.width; ++i)
        {
            for (int j = 0; j < image.height / 2; ++j)
            {
                for (int k = 0; k < 3; ++k)
                {
                    swap(image(i, j, k), image(i, image.height - j - 1, k));
                }
            }
        }
    }
    else
    {
        cout << "Invalid flip option.\n";
    }
}

void Blur() //8th filter
{
    if (!currentImage)
    {
        cout << "No image loaded!\n";
        return;
    }

    Image temp(currentImage->width, currentImage->height);

    int radius = 5;
    for (int x = 0; x < currentImage->width; x++)
    {
        for (int y = 0; y < currentImage->height; y++)
        {
            int R = 0, G = 0, B = 0, counter = 0;

            for (int i = -radius; i <= radius; i++)
            {
                for (int j = -radius; j <= radius; j++)
                {
                    int newX = x + i, newY = y + j;
                    if (newX >= 0 && newX < currentImage->width && newY >= 0 && newY < currentImage->height)
                    {
                        R += (*currentImage)(newX, newY, 0);
                        G += (*currentImage)(newX, newY, 1);
                        B += (*currentImage)(newX, newY, 2);
                        counter++;
                    }
                }
            }

            temp(x, y, 0) = R / counter;
            temp(x, y, 1) = G / counter;
            temp(x, y, 2) = B / counter;
        }
    }

    *currentImage = temp;
    cout << "Blur filter applied!\n";
}

void MergeImage(Image &image) // Ninth filter (Mazen)
{
    string filename;
    cout << "Enter the filename of the image to merge: ";
    cin >> filename;

    try
    {
        Image secondImage(filename);

        // check if the images have the same dimensions <متساويه>
        if (image.width == secondImage.width && image.height == secondImage.height)
        {
            for (int i = 0; i < image.width; ++i)
            {
                for (int j = 0; j < image.height; ++j)
                {
                    for (int k = 0; k < 3; ++k)
                    {
                        image(i, j, k) = (image(i, j, k) + secondImage(i, j, k)) / 2;
                    }
                }
            }
        }
        else // if the images have different dimensions <مش نفس الطول>
        {
            cout << "\nImages have different sizes! Choose an option:\n";
            cout << "1) Resize both to maximum width & height and merge\n";
            cout << "2) Merge only the common (overlapping) area\n";
            cout << "Enter choice: ";
            int choice;
            cin >> choice;

            if (choice == 1)
            {
                int maxW = max(image.width, secondImage.width);
                int maxH = max(image.height, secondImage.height);

                Image mergedImage(maxW, maxH);

                for (int i = 0; i < maxW; ++i)
                {
                    for (int j = 0; j < maxH; ++j)
                    {
                        int firstImage_i = i * image.width / maxW;
                        int firstImage_j = j * image.height / maxH;

                        int secondImage_i = i * secondImage.width / maxW;
                        int secondImage_j = j * secondImage.height / maxH;

                        for (int k = 0; k < 3; ++k)
                        {
                            mergedImage(i, j, k) = (image(firstImage_i, firstImage_j, k) + secondImage(secondImage_i, secondImage_j, k)) / 2;
                        }
                    }
                }
                image = mergedImage;
            }
            else if (choice == 2)
            {
                int minW = min(image.width, secondImage.width);
                int minH = min(image.height, secondImage.height);

                Image mergedImage(minW, minH);

                for (int i = 0; i < minW; ++i)
                {
                    for (int j = 0; j < minH; ++j)
                    {
                        for (int k = 0; k < 3; ++k)
                        {
                            mergedImage(i, j, k) = (image(i, j, k) + secondImage(i, j, k)) / 2;
                        }
                    }
                }
                image = mergedImage;
            }
            else
            {
                cout << "Invalid merge option.\n";
            }
        }
    }
    catch (const exception &e)
    {
        cout << "Error loading merge image: " << e.what() << "\n";
    }
    catch (...)
    {
        cout << "Failed to open or merge image file.\n";
    }
}

void Resize() //12th filter
{
    if (!currentImage)
    {
        cout << "No image loaded!\n";
        return;
    }

    int newW, newH;
    cout << "Enter new width and height: ";
    cin >> newW >> newH;

    if (newW <= 0 || newH <= 0)
    {
        cout << "Invalid dimensions!\n";
        return;
    }

    Image resized(newW, newH);

    float scaleX = (float)currentImage->width / newW;
    float scaleY = (float)currentImage->height / newH;

    for (int x = 0; x < newW; x++)
    {
        for (int y = 0; y < newH; y++)
        {
            int srcX = (int)(x * scaleX);
            int srcY = (int)(y * scaleY);

            if (srcX >= currentImage->width)
                srcX = currentImage->width - 1;
            if (srcY >= currentImage->height)
                srcY = currentImage->height - 1;

            for (int c = 0; c < currentImage->channels; c++)
            {
                unsigned char px = (*currentImage)(srcX, srcY, c);
                resized(x, y, c) = px;
            }
        }
    }

    *currentImage = resized;
    cout << "Resize filter applied!\n";
}

void Infrared(Image& image) //16th filter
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

            image(i, j, 0) = 255;
            image(i, j, 1) = 255 - avg;
            image(i, j, 2) = 255 - avg;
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
            Frame(image);
            break;
        case 5:
            flipImage(image);
            break;
        case 6:

            break;
        case 7:

            break;
        case 8:
            Blur(image);
            break;
        case 9:
            MergeImage(image);
            break;
        case 10:

            break;
        case 11:

            break;
        case 12:
            Resize(image);
            break;
        case 13:

            break;
        case 14:

            break;
        case 15:

            break;
        case 16:
            Infrared(image);
            break;
        case 17:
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
