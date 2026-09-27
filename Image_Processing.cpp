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

void DarkenLightenImage(Image &image) //Seventh Filter (Moaz)
{
    cout << "Choose the percentage of Brightness from -100 to 100: ";

    float percentage; // Percentage of the brightness
    cin >> percentage;

    if (percentage > 100 || percentage < -100)
    {
        cout <<"Invalid percentage!";
        return;
    }

    percentage /= 100;

    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < 3; ++k)
            {
                unsigned int tester = image(i,j,k); // A tester to know if I multiplied by 1.5 would exceed 255 or no
                if (percentage > 0)
                {
                    if (tester * (1+percentage) > 255)
                    {
                        image(i,j,k) = 255;
                    }
                    else
                    {
                        image(i,j,k) *= (1+percentage); // Increases the brightness by the percentage
                    }
                }
                else
                {
                    image(i,j,k) = image(i,j,k) * percentage * -1; // Decreases the brightness by the percentage
                }
            }
        }
    }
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

Image CropImage(Image &image) // Eleventh Filter (Moaz)
{
    int x, y; // coordinates of the starting point
    int width, height; // the dimension of the cropped image

    cout << "Enter the starting coordinates of the crop: ";
    cin >> x >> y;

    if (x < 0 || y < 0) // validates that the coordinates isn't negative
    {
        cout << "Start coordinates must be non-negative!\n";
        return image;
    }

    cout << "Enter the dimensions of the cropped image (width and height)";
    cin >> width >> height;

    if (width <= 0 || height <= 0) // validates that the dimension is positive
    {
        cout << "Crop dimensions must be positive!\n";
        return image;
    }

    if ((x + width) > image.width)
    {
        cout << "Crop region exceeds image width\n";
        return image;
    }
    if ((y + height) > image.height)
    {
        cout << "Crop region exceeds image height\n";
        return image;
    }

    Image croppedImage(width, height);

    for (int i = 0; i < width; ++i)
    {
        for (int j = 0; j < height; ++j)
        {
            int sourceRow = x + i;
            int sourceCol = y + j;
            for (int k = 0; k < 3; ++k)
            {
                croppedImage(i, j, k) = image(sourceRow, sourceCol, k);
            }
        }
    }

    int choice;
    cout << "1) Save\n";
    cout << "2) Save as a copy\n";
    cin >> choice;

    if (choice == 1)
    {
        image = croppedImage;
        return image;
    }
    else if (choice == 2)
    {
        string filename;
        cout << "Enter filename to save: ";
        cin >> filename;

        croppedImage.saveImage(filename);
        return croppedImage;
    }
    else
    {
        cout << "Invalid choice, returning original image unchanged.\n";
        return image;
    }
}

void PurpleTint(Image &image) // Fifteenth Filter (Moaz)
{
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            int newR = static_cast<int>(image(i, j, 0) * 1.19);
            int newG = static_cast<int>(image(i, j, 1) * 0.8);
            int newB = static_cast<int>(image(i, j, 2) * 1.2);

            if (newR > 255) newR = 255;
            if (newR < 0)   newR = 0;

            if (newG > 255) newG = 255;
            if (newG < 0)   newG = 0;

            if (newB > 255) newB = 255;
            if (newB < 0)   newB = 0;

            image(i, j, 0) = static_cast<unsigned char>(newR);
            image(i, j, 1) = static_cast<unsigned char>(newG);
            image(i, j, 2) = static_cast<unsigned char>(newB);
        }
    }
}

int main()
{
    string filename;
    cout << "Enter image filename to load: ";
    getline(cin, filename);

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
            MergeImage(image);
            break;
        case 10:

            break;
        case 11:
            CropImage(image);
            break;
        case 12:

            break;
        case 13:

            break;
        case 14:

            break;
        case 15:
            PurpleTint(image);
            break;
        case 16:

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
