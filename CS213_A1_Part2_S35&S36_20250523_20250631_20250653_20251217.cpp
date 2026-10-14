/*
========================================================================================
Faculty of Computers and Artificial Intelligence - Cairo University
CS213: Object-Oriented Programming (Fall 2026)
Assignment #1 - Part 2 (Beast Level: 18 Filters + CLI Menu / GUI)
Under Supervision of: Dr. Mohammad El-Ramly

Program Description:
This program is an interactive image processing console application that allows users
to load images (.jpg, .bmp, .png, .tga), apply image manipulation filters (including
the 18 required standard and beast-level filters), and save the results safely.

Team Members & Work Breakdown:
1. Mazen Sameh     - ID: 20250523 - S1, S2   - Filters: 1, 5, 9, 13, 17, 18 + Menu
2. Marwan Yahia    - ID: 20250631 - S19, S20 - Filters: 2, 6, 10, 14
3. Moaz Nasser     - ID: 20250653 - S35, S36 - Filters: 3, 7, 11, 15
4. Aabed Yasser    - ID: 20251217 - S35, S36 - Filters: 4, 8, 12, 16

GitHub Repository: https://github.com/mazensameh770-dev/Image_Processing
Video Demo Link:   https://youtu.be/kShxfKF6yW8
Shared Document:   https://1drv.ms/w/c/0cee5b01585f8e17/IQDLkHIFrkXmRKeHkVJfaaWDAer2iIFgBY0n5Pf5HGNC1mI?e=KkRUWG
========================================================================================
*/
#include <iostream>
#include <utility>
#include <algorithm>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstring>
#include <vector>
#include <stdexcept>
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
    cout << "17) Image Skewing\n";
    cout << "18) Oil painting\n";
    cout << "19) Sepia Filter\n";
    cout << "20) Contrast Filter\n";
    cout << "21) Gamma Correction\n";
    cout << "22) Saturation\n";
    cout << "23) Posterize\n";
    cout << "24) Solarize\n";
    cout << "25) Warm/Cool tint\n";
    cout << "26) Duotone\n";
    cout << "27) Selective color\n";
    cout << "28) Night vision\n";
    cout << "29) Heat map\n";
    cout << "30) Noise/Film grain\n";
    cout << "31) Vignette\n";
    cout << "32) Pixelate/Mosaic\n";
    cout << "33) Histogram equalization\n";
    cout << "34) Sharpen\n";
    cout << "35) Emboss\n";
    cout << "36) Motion blur\n";
    cout << "37) Median filter\n";
    cout << "38) Pencil sketch\n";
    cout << "39) Cartoon\n";
    cout << "40) Glow/Bloom\n";
    cout << "41) Mirror/Kaleidoscope\n";
    cout << "42) Wave/Ripple\n";
    cout << "43) Swirl\n";
    cout << "44) Fisheye/Bulge\n";
    cout << "45) Arbitrary-angle rotation\n";
    cout << "46) RGB shift/Glitch\n";
    cout << "47) Chroma key\n";
    cout << "48) Load New Image\n";
    cout << "49) Save Image\n";
    cout << "0) Exit\n";
    cout << "Enter your choice: ";
}

bool loadImageSafe(Image &image, string &currentFilename)
{
    while (true)
    {
        cout << "Enter image filename to load: ";
        if (!(getline(cin, currentFilename)))
        {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        try
        {
            image = Image(currentFilename);
            cout << "Image loaded successfully!\n";
            return true;
        }
        catch (const exception &e)
        {
            cout << "Error: Could not load image (" << e.what() << "). Please check the file name and extension and try again.\n";
        }
        catch (...)
        {
            cout << "Error: Failed to open file. Please make sure the file exists and has a valid extension.\n";
        }
    }
}

bool saveImageSafe(Image &image, string &currentFilename)
{
    cout << "\nSave Options:\n";
    cout << "1) Save to same file (" << currentFilename << ")\n";
    cout << "2) Save to a new file\n";
    cout << "Enter choice: ";
    int choice;
    if (!(cin >> choice))
    {
        cout << "Invalid input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = 0;
    }

    string targetFilename = currentFilename;
    if (choice == 2)
    {
        cout << "Enter new filename (e.g. image.jpg, image.png): ";
        if (!(cin >> targetFilename))
        {
            cout << "Invalid filename!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    while (true)
    {
        try
        {
            image.saveImage(targetFilename);
            cout << "Image saved successfully as '" << targetFilename << "'!\n";
            currentFilename = targetFilename;
            return true;
        }
        catch (const exception &e)
        {
            cout << "Error saving image: " << e.what() << "\n";
        }
        catch (...)
        {
            cout << "Error saving image! Please ensure the file extension is valid (.jpg, .bmp, .png, etc.).\n";
        }

        cout << "Do you want to try saving again? (y/n): ";
        char retry;
        if (!(cin >> retry))
        {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            retry = 'n';
        }
        if (retry != 'y' && retry != 'Y')
        {
            return false;
        }
        cout << "Enter new filename: ";
        if (!(cin >> targetFilename))
        {
            cout << "Invalid filename!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

void askToSaveIfModified(Image &image, string &currentFilename, bool &isModified)
{
    if (isModified)
    {
        cout << "You have unsaved changes. Do you want to save the current image? (y/n): ";
        char ans;
        if (!(cin >> ans))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            ans = 'n';
        }
        if (ans == 'y' || ans == 'Y')
        {
            if (saveImageSafe(image, currentFilename))
            {
                isModified = false;
            }
        }
    }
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

void BlackAndWhite(Image &image) // Second filter (Marwan)
{
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            float GrayAvg = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3;
            if (GrayAvg >= 128)
            {
                image(i, j, 0) = 255;
                image(i, j, 1) = 255;
                image(i, j, 2) = 255;
            }
            else
            {
                image(i, j, 0) = 0;
                image(i, j, 1) = 0;
                image(i, j, 2) = 0;
            }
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

void Frame(Image &image, int choice, int R, int G, int B) // Fourth filter (Aabed)
{
    int border = max(image.width, image.height) / 20;
    if (border < 10)
        border = 10;

    Image framed(image.width + 2 * border, image.height + 2 * border);

    if (choice == 1)
    {
        for (int x = 0; x < framed.width; x++)
        {
            for (int y = 0; y < framed.height; y++)
            {
                framed(x, y, 0) = R;
                framed(x, y, 1) = G;
                framed(x, y, 2) = B;
            }
        }
    }
    else if (choice == 2)
    {
        int innerBorder = border / 4;
        if (innerBorder < 2)
            innerBorder = 2;

        for (int x = 0; x < framed.width; x++)
        {
            for (int y = 0; y < framed.height; y++)
            {
                if (x >= border - innerBorder && x < framed.width - (border - innerBorder) &&
                    y >= border - innerBorder && y < framed.height - (border - innerBorder))
                {
                    framed(x, y, 0) = 255;
                    framed(x, y, 1) = 255;
                    framed(x, y, 2) = 255;
                }
                else
                {
                    framed(x, y, 0) = R;
                    framed(x, y, 1) = G;
                    framed(x, y, 2) = B;
                }
            }
        }
    }
    else
    {
        cout << "Invalid choice.\n";
        return;
    }

    for (int x = 0; x < image.width; x++)
    {
        for (int y = 0; y < image.height; y++)
        {
            for (int c = 0; c < image.channels; c++)
                framed(x + border, y + border, c) = image(x, y, c);
        }
    }

    image = framed;
    cout << "Frame filter applied!\n";
}

void Frame(Image &image) // Fourth filter (Aabed)
{
    cout << "Choose Frame Type:\n";
    cout << "1) Simple Frame\n";
    cout << "2) Fancy Frame\n";
    cout << "Enter choice: ";
    int choice;
    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice.\n";
        return;
    }

    int R = 0, G = 0, B = 0;
    cout << "Enter Red value: ";
    if (!(cin >> R))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        R = 0;
    }
    cout << "Enter Green value: ";
    if (!(cin >> G))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        G = 0;
    }
    cout << "Enter Blue value: ";
    if (!(cin >> B))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        B = 0;
    }

    Frame(image, choice, R, G, B);
}

void flipImage(Image &image, int choice) // Fifth filter (Mazen)
{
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

void flipImage(Image &image) // Fifth filter (Mazen)
{
    cout << "Choose Flip Direction:\n";
    cout << "1) Horizontal Flip\n";
    cout << "2) Vertical Flip\n";
    cout << "Enter choice: ";
    int choice;
    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = 0;
    }
    flipImage(image, choice);
}

void rotateImage(Image &image, int choice) // sixth filter (Marwan)
{
    int old_width = image.width;
    int old_height = image.height;

    if (choice == 90)
    {
        Image rotated(old_height, old_width);

        for (int i = 0; i < old_width; ++i)
        {
            for (int j = 0; j < old_height; ++j)
            {
                int new_x = old_height - 1 - j;
                int new_y = i;

                for (int k = 0; k < 3; ++k)
                {
                    rotated(new_x, new_y, k) = image(i, j, k);
                }
            }
        }

        image = rotated;
    }

    else if (choice == 180)
    {
        Image rotated(old_width, old_height);

        for (int i = 0; i < old_width; ++i)
        {
            for (int j = 0; j < old_height; ++j)
            {
                int new_x = old_width - 1 - i;
                int new_y = old_height - 1 - j;

                for (int k = 0; k < 3; ++k)
                {
                    rotated(new_x, new_y, k) = image(i, j, k);
                }
            }
        }

        image = rotated;
    }

    else if (choice == 270)
    {
        Image rotated(old_height, old_width);

        for (int i = 0; i < old_width; ++i)
        {
            for (int j = 0; j < old_height; ++j)
            {
                int new_x = j;
                int new_y = old_width - 1 - i;

                for (int k = 0; k < 3; ++k)
                {
                    rotated(new_x, new_y, k) = image(i, j, k);
                }
            }
        }

        image = rotated;
    }

    else
    {
        cout << "Invalid angle!" << endl;
    }
}

void rotateImage(Image &image) // sixth filter (Marwan)
{
    int choice;
    cout << "Enter rotation angle (90, 180, 270): ";
    cin >> choice;
    rotateImage(image, choice);
}

void DarkenLightenImage(Image &image, float percentage) // Seventh Filter (Moaz)
{
    if (percentage > 100 || percentage < -100)
    {
        cout << "Invalid percentage!";
        return;
    }

    percentage /= 100;

    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < 3; ++k)
            {
                unsigned int tester = image(i, j, k); // A tester to know if I multiplied by 1.5 would exceed 255 or no
                if (percentage > 0)
                {
                    if (tester * (1 + percentage) > 255)
                    {
                        image(i, j, k) = 255;
                    }
                    else
                    {
                        image(i, j, k) *= (1 + percentage); // Increases the brightness by the percentage
                    }
                }
                else if (percentage == 0)
                {
                    return;
                }
                else if (percentage < 0)
                {
                    image(i, j, k) *= (1 + percentage); // Decreases the brightness by the percentage
                }
            }
        }
    }
}

void DarkenLightenImage(Image &image) // Seventh Filter (Moaz)
{
    cout << "Choose the percentage of Brightness from -100 to 100: ";

    float percentage; // Percentage of the brightness
    if (!(cin >> percentage))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid percentage!\n";
        return;
    }
    DarkenLightenImage(image, percentage);
}

void Resize(Image &image, int newW, int newH) // Eighth filter (Aabed)
{
    if (newW <= 0 || newH <= 0)
    {
        cout << "Invalid dimensions!\n";
        return;
    }

    Image resized(newW, newH);

    float scaleX = (float)image.width / newW;
    float scaleY = (float)image.height / newH;

    for (int x = 0; x < newW; x++)
    {
        for (int y = 0; y < newH; y++)
        {
            int srcX = (int)(x * scaleX);
            int srcY = (int)(y * scaleY);

            if (srcX >= image.width)
                srcX = image.width - 1;
            if (srcY >= image.height)
                srcY = image.height - 1;

            for (int c = 0; c < image.channels; c++)
            {
                unsigned char px = image(srcX, srcY, c);
                resized(x, y, c) = px;
            }
        }
    }

    image = resized;
    cout << "Resize filter applied!\n";
}

void Resize(Image &image) // Eighth filter (Aabed)
{
    int newW, newH;
    cout << "Enter new width and height: ";
    if (!(cin >> newW >> newH))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid dimensions!\n";
        return;
    }
    Resize(image, newW, newH);
}

void MergeImage(Image &image, const string &filename, int sizeChoice) // Ninth filter (Mazen)
{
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
            int choice = sizeChoice;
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

void MergeImage(Image &image) // Ninth filter (Mazen)
{
    string filename;
    cout << "Enter the filename of the image to merge: ";
    if (!(cin >> filename))
    {
        cout << "Invalid filename!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int sizeChoice = 1;
    cout << "\nIf sizes differ:\n";
    cout << "1) Resize both to maximum width & height and merge\n";
    cout << "2) Merge only the common (overlapping) area\n";
    cout << "Enter choice: ";
    if (!(cin >> sizeChoice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        sizeChoice = 1;
    }
    MergeImage(image, filename, sizeChoice);
}

void DetectEdges(Image &image) // tenth filter (Marwan)
{
    int width = image.width;
    int height = image.height;

    Image grayImage(width, height);
    Image edgeImage(width, height);

    // Convert to GrayScale
    for (int i = 0; i < width; ++i)
    {
        for (int j = 0; j < height; ++j)
        {
            float gray = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3.0f;
            grayImage(i, j, 0) = gray;
            grayImage(i, j, 1) = gray;
            grayImage(i, j, 2) = gray;
        }
    }

    // Detect edges
    for (int i = 0; i < width - 1; ++i)
    {
        for (int j = 0; j < height; ++j)
        {
            int current = grayImage(i, j, 0);
            int next = grayImage(i + 1, j, 0);

            int difference = abs(current - next);

            if (difference > 30)
            {
                edgeImage(i, j, 0) = 0;
                edgeImage(i, j, 1) = 0;
                edgeImage(i, j, 2) = 0;
            }
            else
            {
                edgeImage(i, j, 0) = 255;
                edgeImage(i, j, 1) = 255;
                edgeImage(i, j, 2) = 255;
            }
        }
    }

    for (int j = 0; j < height; ++j)
    {
        edgeImage(width - 1, j, 0) = 255;
        edgeImage(width - 1, j, 1) = 255;
        edgeImage(width - 1, j, 2) = 255;
    }

    image = edgeImage;
}
void CropImage(Image &image, int x, int y, int width, int height) // Eleventh Filter (Moaz)
{
    if (x < 0 || y < 0 || x >= image.width || y >= image.height) // validates that the coordinates isn't negative and in the image's dimension
    {
        cout << "Start point outside image.\n";
        return;
    }

    if (width <= 0 || height <= 0) // validates that the dimension is positive
    {
        cout << "Dimensions must be positive!\n";
        return;
    }

    if (width > image.width - x || height > image.height - y)
    {
        cout << "Crop exceeds the image.\n";
        return;
    }

    Image croppedImage(width, height);

    for (int i = 0; i < width; ++i)
    {
        for (int j = 0; j < height; ++j)
        {
            int sourceX = x + i;
            int sourceY = y + j;
            for (int k = 0; k < 3; ++k)
            {
                croppedImage(i, j, k) = image(sourceX, sourceY, k);
            }
        }
    }

    image = croppedImage;
}

void CropImage(Image &image) // Eleventh Filter (Moaz)
{
    int x, y;          // coordinates of the starting point
    int width, height; // the dimension of the cropped image

    cout << "Enter the starting coordinates of the crop (x,y): ";
    if (!(cin >> x >> y))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid coordinates!\n";
        return;
    }

    cout << "Enter the dimensions of the cropped image (width & height)";
    if (!(cin >> width >> height))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid dimensions!\n";
        return;
    }

    Image original = image;
    CropImage(image, x, y, width, height);

    int choice;
    cout << "1) Save\n";
    cout << "2) Save as a copy\n";
    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = 0;
    }

    if (choice == 2)
    {
        string filename;
        cout << "Enter filename to save: ";
        if (!(cin >> filename))
        {
            cout << "Invalid filename!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            image = original;
            return;
        }
        image.saveImage(filename);
        image = original;
    }
    else if (choice != 1)
    {
        cout << "Invalid choice, returning original image unchanged.\n";
        image = original;
    }
}

void Blur(Image &image) // Twelfth filter (Aabed)
{
    Image temp(image.width, image.height);

    int radius = 3;
    for (int x = 0; x < image.width; x++)
    {
        for (int y = 0; y < image.height; y++)
        {
            int R = 0, G = 0, B = 0, counter = 0;

            for (int i = -radius; i <= radius; i++)
            {
                for (int j = -radius; j <= radius; j++)
                {
                    int newX = x + i, newY = y + j;
                    if (newX >= 0 && newX < image.width && newY >= 0 && newY < image.height)
                    {
                        R += image(newX, newY, 0);
                        G += image(newX, newY, 1);
                        B += image(newX, newY, 2);
                        counter++;
                    }
                }
            }

            temp(x, y, 0) = R / counter;
            temp(x, y, 1) = G / counter;
            temp(x, y, 2) = B / counter;
        }
    }

    image = temp;
    cout << "Blur filter applied!\n";
}

void WanoSunlightFix(Image &image) // Thirteenth Filter (Mazen)
{
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            int newR = static_cast<int>(image(i, j, 0) * 1.2);
            int newG = static_cast<int>(image(i, j, 1) * 1.1);
            int newB = static_cast<int>(image(i, j, 2) * 0.9);

            if (newR > 255)
                newR = 255;
            if (newR < 0)
                newR = 0;

            if (newG > 255)
                newG = 255;
            if (newG < 0)
                newG = 0;

            if (newB > 255)
                newB = 255;
            if (newB < 0)
                newB = 0;

            image(i, j, 0) = static_cast<unsigned char>(newR);
            image(i, j, 1) = static_cast<unsigned char>(newG);
            image(i, j, 2) = static_cast<unsigned char>(newB);
        }
    }
}

void TVEffect(Image &image) // fourteenth filter (Marwan)
{
    srand(time(0));

    int centerX = image.width / 2;
    int centerY = image.height / 2;

    for (int y = 0; y < image.height; y++)
    {
        int lineNoise = rand() % 70 - 35;
        bool darkLine = (rand() % 7 == 0);

        for (int x = 0; x < image.width; x++)
        {
            int noise = rand() % 120 - 60;
            int effect = noise + lineNoise;

            if (darkLine)
                effect -= 30;

            double dx = (double)(x - centerX) / centerX;
            double dy = (double)(y - centerY) / centerY;
            double distance = sqrt(dx * dx + dy * dy);

            int vignette = 0;

            if (distance > 0.55)
                vignette = (int)((distance - 0.55) * 100);

            for (int c = 0; c < 3; c++)
            {
                int pxl = image.getPixel(x, y, c);
                int newPixel = pxl + effect - vignette;

                if (newPixel < 0)
                    newPixel = 0;

                if (newPixel > 255)
                    newPixel = 255;

                image.setPixel(x, y, c, newPixel);
            }
        }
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

            if (newR > 255)
                newR = 255;
            if (newR < 0)
                newR = 0;

            if (newG > 255)
                newG = 255;
            if (newG < 0)
                newG = 0;

            if (newB > 255)
                newB = 255;
            if (newB < 0)
                newB = 0;

            image(i, j, 0) = static_cast<unsigned char>(newR);
            image(i, j, 1) = static_cast<unsigned char>(newG);
            image(i, j, 2) = static_cast<unsigned char>(newB);
        }
    }
}

void Infrared(Image &image) // Sixteenth filter (Aabed)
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

void SkewImage(Image &image, double angleDegree) // Filter 17 (Mazen - Bouns Level)
{
    double rad = angleDegree * 3.14159265358979323846 / 180.0;
    double tanVal = tan(rad);
    int newWidth = image.width + abs((int)(image.height * tanVal));

    Image skewed(newWidth, image.height);

    // Initialize background with solid white
    for (int x = 0; x < newWidth; ++x)
    {
        for (int y = 0; y < image.height; ++y)
        {

            for (int c = 0; c < 3; ++c)
                skewed(x, y, c) = 255;
        }
    }

    // Shear transformation: new_x = old_x + (y * tan(skew_angle))
    for (int y = 0; y < image.height; ++y)
    {
        int shift = (int)(y * tanVal);
        for (int x = 0; x < image.width; ++x)
        {
            int newX = x + shift;
            if (newX >= 0 && newX < newWidth)
            {

                for (int c = 0; c < 3; ++c)
                    skewed(newX, y, c) = image(x, y, c);
            }
        }
    }
    image = skewed;
    cout << "Image Skewing applied successfully!\n";
}

void SkewImage(Image &image) // Filter 17 (Mazen - Bouns Level)
{
    double angleDegree;
    cout << "Enter skew angle in degrees (e.g., 20 or 30): ";
    if (!(cin >> angleDegree))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    SkewImage(image, angleDegree);
}

void OilPainting(Image &image, int radius, int intensityLevels) // Filter 18 (Mazen - Bouns Level)
{
    if (radius < 1)
        radius = 1;
    if (radius > 10)
        radius = 10;
    if (intensityLevels < 2)
        intensityLevels = 2;
    if (intensityLevels > 20)
        intensityLevels = 20;

    Image result(image.width, image.height);

    for (int x = 0; x < image.width; ++x)
    {
        for (int y = 0; y < image.height; ++y)
        {
            int intensityCount[21] = {0};
            int sumR[21] = {0}, sumG[21] = {0}, sumB[21] = {0};

            for (int i = -radius; i <= radius; ++i)
            {
                for (int j = -radius; j <= radius; ++j)
                {
                    int nx = x + i, ny = y + j;
                    if (nx >= 0 && nx < image.width && ny >= 0 && ny < image.height)
                    {
                        int r = image(nx, ny, 0);
                        int g = image(nx, ny, 1);
                        int b = image(nx, ny, 2);

                        int curIntensity = ((r + g + b) / 3) * intensityLevels / 255;
                        if (curIntensity >= intensityLevels)
                            curIntensity = intensityLevels - 1;
                        if (curIntensity < 0)
                            curIntensity = 0;

                        intensityCount[curIntensity]++;
                        sumR[curIntensity] += r;
                        sumG[curIntensity] += g;
                        sumB[curIntensity] += b;
                    }
                }
            }

            int maxCount = 0, maxIndex = 0;
            for (int k = 0; k < intensityLevels; ++k)
            {
                if (intensityCount[k] > maxCount)
                {
                    maxCount = intensityCount[k];
                    maxIndex = k;
                }
            }

            if (maxCount > 0)
            {
                result(x, y, 0) = sumR[maxIndex] / maxCount;
                result(x, y, 1) = sumG[maxIndex] / maxCount;
                result(x, y, 2) = sumB[maxIndex] / maxCount;
            }
            else
            {
                result(x, y, 0) = image(x, y, 0);
                result(x, y, 1) = image(x, y, 1);
                result(x, y, 2) = image(x, y, 2);
            }
        }
    }
    image = result;
    cout << "Oil Painting filter applied successfully!\n";
}

void OilPainting(Image &image) // Filter 18 (Mazen - Bouns Level)
{
    int radius = 4;
    int intensityLevels = 10;

    cout << "Enter brush radius (1 to 10, default 4): ";
    if (!(cin >> radius))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        radius = 4;
    }

    cout << "Enter intensity levels (2 to 20, default 10): ";
    if (!(cin >> intensityLevels))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        intensityLevels = 10;
    }
    OilPainting(image, radius, intensityLevels);
}

void Sepia(Image &image)
{
    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            // read all three ORIGINAL channels before writing any of them
            int r = image(x, y, 0);
            int g = image(x, y, 1);
            int b = image(x, y, 2);

            int newR = (int)(0.393 * r + 0.769 * g + 0.189 * b);
            int newG = (int)(0.349 * r + 0.686 * g + 0.168 * b);
            int newB = (int)(0.272 * r + 0.534 * g + 0.131 * b);

            image(x, y, 0) = (unsigned char)min(255, newR);
            image(x, y, 1) = (unsigned char)min(255, newG);
            image(x, y, 2) = (unsigned char)min(255, newB);
        }
    }
}

void Contrast(Image &image, double factor)
{
    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                int v = (int)((image(x, y, c) - 128) * factor + 128);
                v = max(0, min(255, v));
                image(x, y, c) = (unsigned char)v;
            }
        }
    }
}

void Contrast(Image &image)
{
    double factor;
    cout << "Enter the contrast factor, 1 = no change (" << 0.0 << " to " << 2.0 << "): ";
    while (!(cin >> factor) || factor < 0.0 || factor > 2.0)
    {
        cout << "Invalid input! Enter a value from " << 0.0 << " to " << 2.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Contrast(image, factor);
}

void Gamma(Image &image, double gamma)
{
    // same input always gives same output, so build a lookup table once
    unsigned char lut[256];
    for (int i = 0; i < 256; ++i)
    {
        double v = 255.0 * pow(i / 255.0, 1.0 / gamma) + 0.5;
        lut[i] = (unsigned char)min(255.0, v);
    }

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                image(x, y, c) = lut[image(x, y, c)];
            }
        }
    }
}

void Gamma(Image &image)
{
    double gamma;
    cout << "Enter the gamma value, >1 brightens, <1 darkens, 1 = no change (" << 0.2 << " to " << 5.0 << "): ";
    while (!(cin >> gamma) || gamma < 0.2 || gamma > 5.0)
    {
        cout << "Invalid input! Enter a value from " << 0.2 << " to " << 5.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Gamma(image, gamma);
}

void Saturation(Image &image, double s)
{
    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            double gray = 0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2);

            for (int c = 0; c < 3; ++c)
            {
                int v = (int)(gray + (image(x, y, c) - gray) * s);
                v = max(0, min(255, v));
                image(x, y, c) = (unsigned char)v;
            }
        }
    }
}

void Saturation(Image &image)
{
    double s;
    cout << "Enter the saturation, 0 = grayscale, 1 = no change (" << 0.0 << " to " << 3.0 << "): ";
    while (!(cin >> s) || s < 0.0 || s > 3.0)
    {
        cout << "Invalid input! Enter a value from " << 0.0 << " to " << 3.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Saturation(image, s);
}

void Posterize(Image &image, int levels)
{
    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                int bucket = image(x, y, c) * levels / 256; // 0 .. levels-1
                int v = bucket * 255 / (levels - 1);        // top bucket becomes exactly 255
                image(x, y, c) = (unsigned char)v;
            }
        }
    }
}

void Posterize(Image &image)
{
    int levels;
    cout << "Enter the number of tones per channel (" << 2 << " to " << 16 << "): ";
    while (!(cin >> levels) || levels < 2 || levels > 16)
    {
        cout << "Invalid input! Enter a value from " << 2 << " to " << 16 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Posterize(image, levels);
}

void Solarize(Image &image)
{
    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                if (image(x, y, c) >= 128)
                {
                    image(x, y, c) = (unsigned char)(255 - image(x, y, c));
                }
            }
        }
    }
}

void WarmCoolTint(Image &image, int choice)
{
    bool warm = (choice == 1);

    double rMul = warm ? 1.2 : 0.85;
    double bMul = warm ? 0.85 : 1.2;

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            int newR = (int)(image(x, y, 0) * rMul);
            int newB = (int)(image(x, y, 2) * bMul);

            image(x, y, 0) = (unsigned char)min(255, newR);
            // green stays the same
            image(x, y, 2) = (unsigned char)min(255, newB);
        }
    }
}

void WarmCoolTint(Image &image)
{
    cout << "1) Warm tint\n2) Cool tint\n";
    int choice;
    cout << "Enter your choice (" << 1 << " to " << 2 << "): ";
    while (!(cin >> choice) || choice < 1 || choice > 2)
    {
        cout << "Invalid input! Enter a value from " << 1 << " to " << 2 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    WarmCoolTint(image, choice);
}

void Duotone(Image &image, int darkR, int darkG, int darkB, int lightR, int lightG, int lightB)
{
    int dark[3] = {darkR, darkG, darkB};
    int light[3] = {lightR, lightG, lightB};

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            double gray = 0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2);
            double t = gray / 255.0; // 0 = dark color, 1 = light color

            for (int c = 0; c < 3; ++c)
            {
                int v = (int)(dark[c] * (1.0 - t) + light[c] * t);
                v = max(0, min(255, v));
                image(x, y, c) = (unsigned char)v;
            }
        }
    }
}

void Duotone(Image &image)
{
    int dark[3], light[3];
    const char *names[3] = {"Red", "Green", "Blue"};

    // 3 values for the shadow color, then 3 values for the highlight color
    for (int i = 0; i < 6; ++i)
    {
        int *target = (i < 3) ? &dark[i] : &light[i - 3];
        const char *which = (i < 3) ? "shadow" : "highlight";

        cout << "Enter the " << which << " color's " << names[i % 3] << " value (0 to 255): ";
        while (!(cin >> *target) || *target < 0 || *target > 255)
        {
            cout << "Invalid input! Enter a value from 0 to 255: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    Duotone(image, dark[0], dark[1], dark[2], light[0], light[1], light[2]);
}

void SelectiveColor(Image &image, int margin)
{
    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            int r = image(x, y, 0);
            int g = image(x, y, 1);
            int b = image(x, y, 2);

            bool isRed = (r > g + margin) && (r > b + margin);
            if (!isRed)
            {
                int gray = (int)(0.299 * r + 0.587 * g + 0.114 * b);
                image(x, y, 0) = (unsigned char)gray;
                image(x, y, 1) = (unsigned char)gray;
                image(x, y, 2) = (unsigned char)gray;
            }
        }
    }
}

void SelectiveColor(Image &image)
{
    int margin;
    cout << "Enter how much stronger red must be than green and blue to be kept (" << 0 << " to " << 100 << "): ";
    while (!(cin >> margin) || margin < 0 || margin > 100)
    {
        cout << "Invalid input! Enter a value from " << 0 << " to " << 100 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    SelectiveColor(image, margin);
}

void NightVision(Image &image, double boost, int noiseAmount)
{
    srand((unsigned)time(0));

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            double gray = 0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2);
            int noise = rand() % (2 * noiseAmount + 1) - noiseAmount;

            int g = (int)(gray * boost) + noise;
            g = max(0, min(255, g));

            image(x, y, 0) = 0;
            image(x, y, 1) = (unsigned char)g;
            image(x, y, 2) = 0;
        }
    }
}

void NightVision(Image &image)
{
    double boost;
    cout << "Enter the brightness boost, 1 = no change (" << 0.5 << " to " << 3.0 << "): ";
    while (!(cin >> boost) || boost < 0.5 || boost > 3.0)
    {
        cout << "Invalid input! Enter a value from " << 0.5 << " to " << 3.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    int noiseAmount;
    cout << "Enter the noise amount (" << 0 << " to " << 50 << "): ";
    while (!(cin >> noiseAmount) || noiseAmount < 0 || noiseAmount > 50)
    {
        cout << "Invalid input! Enter a value from " << 0 << " to " << 50 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    NightVision(image, boost, noiseAmount);
}

void HeatMap(Image &image)
{
    // gradient stops, dark to bright: blue, cyan, green, yellow, red
    int stops[5][3] = {
        {0, 0, 255},
        {0, 255, 255},
        {0, 255, 0},
        {255, 255, 0},
        {255, 0, 0}};

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            double gray = 0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2);
            double pos = gray / 255.0 * 4.0; // position along the 4 gradient segments
            int seg = (int)pos;
            if (seg > 3)
                seg = 3;
            double f = pos - seg; // how far into this segment

            for (int c = 0; c < 3; ++c)
            {
                int v = (int)(stops[seg][c] * (1.0 - f) + stops[seg + 1][c] * f);
                image(x, y, c) = (unsigned char)max(0, min(255, v));
            }
        }
    }
}

void Noise(Image &image, int amount)
{
    srand((unsigned)time(0));

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            // one offset per pixel -> gray grain
            // (generate a new offset inside the channel loop for colored noise)
            int offset = rand() % (2 * amount + 1) - amount;

            for (int c = 0; c < 3; ++c)
            {
                int v = image(x, y, c) + offset;
                image(x, y, c) = (unsigned char)max(0, min(255, v));
            }
        }
    }
}

void Noise(Image &image)
{
    int amount;
    cout << "Enter the maximum brightness change (+/-) (" << 0 << " to " << 100 << "): ";
    while (!(cin >> amount) || amount < 0 || amount > 100)
    {
        cout << "Invalid input! Enter a value from " << 0 << " to " << 100 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Noise(image, amount);
}

void Vignette(Image &image, double percent)
{
    double strength = percent / 100.0;

    double cx = (image.width - 1) / 2.0;
    double cy = (image.height - 1) / 2.0;
    double maxDist = sqrt(cx * cx + cy * cy);
    if (maxDist == 0)
        return;

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            double d = sqrt((x - cx) * (x - cx) + (y - cy) * (y - cy)) / maxDist; // 0 center .. 1 corner
            double factor = 1.0 - strength * d * d;
            if (factor < 0)
                factor = 0;

            for (int c = 0; c < 3; ++c)
            {
                image(x, y, c) = (unsigned char)(image(x, y, c) * factor);
            }
        }
    }
}

void Vignette(Image &image)
{
    double percent;
    cout << "Enter the vignette strength in percent, 0 = no effect (" << 0.0 << " to " << 100.0 << "): ";
    while (!(cin >> percent) || percent < 0.0 || percent > 100.0)
    {
        cout << "Invalid input! Enter a value from " << 0.0 << " to " << 100.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Vignette(image, percent);
}

void Pixelate(Image &image, int block)
{
    // outer loops jump by the block size
    for (int by = 0; by < image.height; by += block)
    {
        for (int bx = 0; bx < image.width; bx += block)
        {
            // blocks at the right/bottom edges may be smaller
            int endY = min(by + block, image.height);
            int endX = min(bx + block, image.width);

            long long sum[3] = {0, 0, 0};
            int count = 0;

            for (int y = by; y < endY; ++y)
            {
                for (int x = bx; x < endX; ++x)
                {
                    for (int c = 0; c < 3; ++c)
                        sum[c] += image(x, y, c);
                    ++count;
                }
            }

            for (int y = by; y < endY; ++y)
            {
                for (int x = bx; x < endX; ++x)
                {
                    for (int c = 0; c < 3; ++c)
                        image(x, y, c) = (unsigned char)(sum[c] / count);
                }
            }
        }
    }
}

void Pixelate(Image &image)
{
    int maxBlock = min(50, min(image.width, image.height));
    int block;
    cout << "Enter the block size in pixels, 1 = no change (" << 1 << " to " << maxBlock << "): ";
    while (!(cin >> block) || block < 1 || block > maxBlock)
    {
        cout << "Invalid input! Enter a value from " << 1 << " to " << maxBlock << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Pixelate(image, block);
}

void HistogramEqualization(Image &image)
{
    int w = image.width, h = image.height;

    // pass 1 (read only): brightness histogram
    int hist[256] = {0};
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int lum = (int)(0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2));
            hist[lum]++;
        }
    }

    // cumulative distribution
    int cdf[256];
    int running = 0;
    for (int i = 0; i < 256; ++i)
    {
        running += hist[i];
        cdf[i] = running;
    }

    int cdfMin = 0;
    for (int i = 0; i < 256; ++i)
    {
        if (hist[i] > 0)
        {
            cdfMin = cdf[i];
            break;
        }
    }

    int total = w * h;
    if (total == cdfMin)
        return; // flat image, nothing to equalize

    int lut[256];
    for (int i = 0; i < 256; ++i)
    {
        int v = (int)((double)(cdf[i] - cdfMin) / (total - cdfMin) * 255.0 + 0.5);
        lut[i] = max(0, min(255, v));
    }

    // pass 2 (write): scale R, G, B by newBrightness / oldBrightness to keep the colors
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int oldLum = (int)(0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2));
            int newLum = lut[oldLum];

            if (oldLum == 0)
            {
                for (int c = 0; c < 3; ++c)
                    image(x, y, c) = (unsigned char)newLum;
            }
            else
            {
                double scale = (double)newLum / oldLum;
                for (int c = 0; c < 3; ++c)
                {
                    int v = (int)(image(x, y, c) * scale);
                    image(x, y, c) = (unsigned char)max(0, min(255, v));
                }
            }
        }
    }
}

void Sharpen(Image &image)
{
    int k[3][3] = {
        {0, -1, 0},
        {-1, 5, -1},
        {0, -1, 0}};

    Image result(image.width, image.height);

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                int sum = 0;

                for (int dy = -1; dy <= 1; ++dy)
                {
                    for (int dx = -1; dx <= 1; ++dx)
                    {
                        // edge pixels: reuse the nearest valid pixel so the kernel sum stays 1
                        int nx = min(max(x + dx, 0), image.width - 1);
                        int ny = min(max(y + dy, 0), image.height - 1);
                        sum += image(nx, ny, c) * k[dy + 1][dx + 1];
                    }
                }
                result(x, y, c) = (unsigned char)max(0, min(255, sum));
            }
        }
    }
    image = result;
}

void Emboss(Image &image)
{
    int w = image.width, h = image.height;
    int k[3][3] = {
        {-2, -1, 0},
        {-1, 1, 1},
        {0, 1, 2}};

    // gray copy, so the image itself can be overwritten safely afterwards
    vector<int> gray(w * h);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            gray[y * w + x] = (int)(0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2));

    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int sum = 0;
            for (int dy = -1; dy <= 1; ++dy)
            {
                for (int dx = -1; dx <= 1; ++dx)
                {
                    int nx = min(max(x + dx, 0), w - 1);
                    int ny = min(max(y + dy, 0), h - 1);
                    sum += gray[ny * w + nx] * k[dy + 1][dx + 1];
                }
            }

            int v = max(0, min(255, sum + 128)); // kernel sums to 0, so +128 puts flat areas at mid-gray
            image(x, y, 0) = (unsigned char)v;
            image(x, y, 1) = (unsigned char)v;
            image(x, y, 2) = (unsigned char)v;
        }
    }
}

void MotionBlur(Image &image, int n)
{
    int half = n / 2;

    Image result(image.width, image.height);

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                int sum = 0, count = 0;
                for (int k = x - half; k <= x + half; ++k) // same row only
                {
                    if (k < 0 || k >= image.width)
                        continue;
                    sum += image(k, y, c);
                    ++count;
                }
                result(x, y, c) = (unsigned char)(sum / count);
            }
        }
    }
    image = result;
}

void MotionBlur(Image &image)
{
    int maxLen = min(100, image.width);
    int n;
    cout << "Enter the blur length in pixels, 1 = no change (" << 1 << " to " << maxLen << "): ";
    while (!(cin >> n) || n < 1 || n > maxLen)
    {
        cout << "Invalid input! Enter a value from " << 1 << " to " << maxLen << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    MotionBlur(image, n);
}

void MedianFilter(Image &image, int radius)
{
    Image result(image.width, image.height);
    vector<int> vals;
    vals.reserve((2 * radius + 1) * (2 * radius + 1));

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                vals.clear();
                for (int dy = -radius; dy <= radius; ++dy)
                {
                    for (int dx = -radius; dx <= radius; ++dx)
                    {
                        int nx = x + dx, ny = y + dy;
                        if (nx < 0 || nx >= image.width || ny < 0 || ny >= image.height)
                            continue;
                        vals.push_back(image(nx, ny, c));
                    }
                }
                nth_element(vals.begin(), vals.begin() + vals.size() / 2, vals.end());
                result(x, y, c) = (unsigned char)vals[vals.size() / 2];
            }
        }
    }
    image = result;
}

void MedianFilter(Image &image)
{
    int radius;
    cout << "Enter the radius (1 to 5, 1 = 3x3 window): ";
    while (!(cin >> radius) || radius < 1 || radius > 5)
    {
        cout << "Invalid input! Enter a value from 1 to 5: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    MedianFilter(image, radius);
}

void PencilSketch(Image &image, int r)
{
    int w = image.width, h = image.height;

    vector<int> gray(w * h), inv(w * h), tmp(w * h);

    // step 1 + 2: gray copy and inverted copy
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int g = (int)(0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2));
            gray[y * w + x] = g;
            inv[y * w + x] = 255 - g;
        }
    }

    // step 3: blur the inverted copy (horizontal pass, then vertical pass)
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int sum = 0, count = 0;
            for (int k = x - r; k <= x + r; ++k)
            {
                if (k < 0 || k >= w)
                    continue;
                sum += inv[y * w + k];
                ++count;
            }
            tmp[y * w + x] = sum / count;
        }
    }
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int sum = 0, count = 0;
            for (int k = y - r; k <= y + r; ++k)
            {
                if (k < 0 || k >= h)
                    continue;
                sum += tmp[k * w + x];
                ++count;
            }
            inv[y * w + x] = sum / count;
        }
    }

    // step 4: color dodge
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int b = inv[y * w + x];
            int v = (b >= 255) ? 255 : min(255, gray[y * w + x] * 255 / (255 - b)); // avoid divide by zero

            image(x, y, 0) = (unsigned char)v;
            image(x, y, 1) = (unsigned char)v;
            image(x, y, 2) = (unsigned char)v;
        }
    }
}

void PencilSketch(Image &image)
{
    int r;
    cout << "Enter the blur radius (" << 1 << " to " << 30 << "): ";
    while (!(cin >> r) || r < 1 || r > 30)
    {
        cout << "Invalid input! Enter a value from " << 1 << " to " << 30 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    PencilSketch(image, r);
}

void Cartoon(Image &image, int levels, int edgeThreshold)
{
    int w = image.width, h = image.height;

    // gray copy of the ORIGINAL image
    vector<int> gray(w * h);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            gray[y * w + x] = (int)(0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2));

    auto G = [&](int x, int y)
    {
        x = min(max(x, 0), w - 1);
        y = min(max(y, 0), h - 1);
        return gray[y * w + x];
    };

    // Sobel edge strength on the gray copy
    vector<int> edge(w * h);
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int gx = -G(x - 1, y - 1) + G(x + 1, y - 1) - 2 * G(x - 1, y) + 2 * G(x + 1, y) - G(x - 1, y + 1) + G(x + 1, y + 1);
            int gy = -G(x - 1, y - 1) - 2 * G(x, y - 1) - G(x + 1, y - 1) + G(x - 1, y + 1) + 2 * G(x, y + 1) + G(x + 1, y + 1);
            edge[y * w + x] = abs(gx) + abs(gy);
        }
    }

    // posterize the colors, paint strong edges black
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                if (edge[y * w + x] > edgeThreshold)
                {
                    image(x, y, c) = 0;
                }
                else
                {
                    int bucket = image(x, y, c) * levels / 256;
                    image(x, y, c) = (unsigned char)(bucket * 255 / (levels - 1));
                }
            }
        }
    }
}

void Cartoon(Image &image)
{
    int levels;
    cout << "Enter the number of color levels (" << 2 << " to " << 16 << "): ";
    while (!(cin >> levels) || levels < 2 || levels > 16)
    {
        cout << "Invalid input! Enter a value from " << 2 << " to " << 16 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    int edgeThreshold;
    cout << "Enter the edge threshold, lower = more outlines (" << 0 << " to " << 500 << "): ";
    while (!(cin >> edgeThreshold) || edgeThreshold < 0 || edgeThreshold > 500)
    {
        cout << "Invalid input! Enter a value from " << 0 << " to " << 500 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Cartoon(image, levels, edgeThreshold);
}

void Bloom(Image &image, int threshold, int r, double strength)
{
    int w = image.width, h = image.height;

    vector<int> layer(w * h * 3, 0), tmp(w * h * 3, 0);

    // step 1: keep only the bright pixels
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int lum = (int)(0.299 * image(x, y, 0) + 0.587 * image(x, y, 1) + 0.114 * image(x, y, 2));
            if (lum >= threshold)
            {
                for (int c = 0; c < 3; ++c)
                    layer[(y * w + x) * 3 + c] = image(x, y, c);
            }
        }
    }

    // step 2: blur that layer (horizontal pass, then vertical pass)
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                int sum = 0, count = 0;
                for (int k = x - r; k <= x + r; ++k)
                {
                    if (k < 0 || k >= w)
                        continue;
                    sum += layer[(y * w + k) * 3 + c];
                    ++count;
                }
                tmp[(y * w + x) * 3 + c] = sum / count;
            }
        }
    }
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                int sum = 0, count = 0;
                for (int k = y - r; k <= y + r; ++k)
                {
                    if (k < 0 || k >= h)
                        continue;
                    sum += tmp[(k * w + x) * 3 + c];
                    ++count;
                }
                layer[(y * w + x) * 3 + c] = sum / count;
            }
        }
    }

    // step 3: add the glow back onto the original (clamped)
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                int v = image(x, y, c) + (int)(layer[(y * w + x) * 3 + c] * strength);
                image(x, y, c) = (unsigned char)min(255, v);
            }
        }
    }
}

void Bloom(Image &image)
{
    int threshold;
    cout << "Enter the brightness threshold, only brighter pixels glow (" << 0 << " to " << 255 << "): ";
    while (!(cin >> threshold) || threshold < 0 || threshold > 255)
    {
        cout << "Invalid input! Enter a value from " << 0 << " to " << 255 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    int r;
    cout << "Enter the glow radius (" << 1 << " to " << 50 << "): ";
    while (!(cin >> r) || r < 1 || r > 50)
    {
        cout << "Invalid input! Enter a value from " << 1 << " to " << 50 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    double strength;
    cout << "Enter the glow strength (" << 0.0 << " to " << 2.0 << "): ";
    while (!(cin >> strength) || strength < 0.0 || strength > 2.0)
    {
        cout << "Invalid input! Enter a value from " << 0.0 << " to " << 2.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Bloom(image, threshold, r, strength);
}

void MirrorKaleidoscope(Image &image)
{
    // step 1: copy the left half onto the right half (flipped)
    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width / 2; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                image(image.width - 1 - x, y, c) = image(x, y, c);
            }
        }
    }

    // step 2: copy the top half onto the bottom half (flipped)
    for (int y = 0; y < image.height / 2; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int c = 0; c < 3; ++c)
            {
                image(x, image.height - 1 - y, c) = image(x, y, c);
            }
        }
    }
}

void Wave(Image &image, double amplitude, double wavelength)
{
    const double PI = 3.14159265358979323846;

    Image result(image.width, image.height);

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            int srcX = x + (int)(amplitude * sin(2.0 * PI * y / wavelength));
            srcX = min(max(srcX, 0), image.width - 1);

            for (int c = 0; c < 3; ++c)
            {
                result(x, y, c) = image(srcX, y, c);
            }
        }
    }
    image = result;
}

void Wave(Image &image)
{
    double maxAmp = image.width / 4.0;
    double amplitude;
    cout << "Enter the wave amplitude in pixels (" << 0.0 << " to " << maxAmp << "): ";
    while (!(cin >> amplitude) || amplitude < 0.0 || amplitude > maxAmp)
    {
        cout << "Invalid input! Enter a value from " << 0.0 << " to " << maxAmp << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    double maxWave = max(10, image.height);
    double wavelength;
    cout << "Enter the wavelength in rows (" << 10.0 << " to " << maxWave << "): ";
    while (!(cin >> wavelength) || wavelength < 10.0 || wavelength > maxWave)
    {
        cout << "Invalid input! Enter a value from " << 10.0 << " to " << maxWave << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Wave(image, amplitude, wavelength);
}

void Swirl(Image &image, double strength)
{
    double cx = (image.width - 1) / 2.0;
    double cy = (image.height - 1) / 2.0;
    double radius = min(image.width, image.height) / 2.0;

    Image result(image.width, image.height);

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            double dx = x - cx, dy = y - cy;
            double r = sqrt(dx * dx + dy * dy);

            int sx = x, sy = y; // outside the swirl radius: copy unchanged
            if (r < radius)
            {
                double angle = atan2(dy, dx) + strength * (1.0 - r / radius);
                sx = (int)round(cx + r * cos(angle));
                sy = (int)round(cy + r * sin(angle));
            }
            sx = min(max(sx, 0), image.width - 1);
            sy = min(max(sy, 0), image.height - 1);

            for (int c = 0; c < 3; ++c)
            {
                result(x, y, c) = image(sx, sy, c);
            }
        }
    }
    image = result;
}

void Swirl(Image &image)
{
    double strength;
    cout << "Enter the swirl strength, negative = opposite direction (" << -10.0 << " to " << 10.0 << "): ";
    while (!(cin >> strength) || strength < -10.0 || strength > 10.0)
    {
        cout << "Invalid input! Enter a value from " << -10.0 << " to " << 10.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Swirl(image, strength);
}

void Fisheye(Image &image, double p)
{
    double cx = (image.width - 1) / 2.0;
    double cy = (image.height - 1) / 2.0;
    if (cx == 0 || cy == 0)
        return;

    Image result(image.width, image.height);

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            double nx = (x - cx) / cx; // normalized to [-1, 1]
            double ny = (y - cy) / cy;
            double r = sqrt(nx * nx + ny * ny);

            int sx = x, sy = y;
            if (r > 0 && r < 1.0)
            {
                double scale = pow(r, p) / r; // new radius / old radius
                sx = (int)round(cx + nx * scale * cx);
                sy = (int)round(cy + ny * scale * cy);
            }
            sx = min(max(sx, 0), image.width - 1);
            sy = min(max(sy, 0), image.height - 1);

            for (int c = 0; c < 3; ++c)
            {
                result(x, y, c) = image(sx, sy, c);
            }
        }
    }
    image = result;
}

void Fisheye(Image &image)
{
    double p;
    cout << "Enter the power, >1 bulges, <1 pinches, 1 = no change (" << 0.5 << " to " << 3.0 << "): ";
    while (!(cin >> p) || p < 0.5 || p > 3.0)
    {
        cout << "Invalid input! Enter a value from " << 0.5 << " to " << 3.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Fisheye(image, p);
}

void RotateArbitrary(Image &image, double degrees, int fillChoice)
{
    const double PI = 3.14159265358979323846;
    int fill = (fillChoice == 1) ? 0 : 255;

    double a = degrees * PI / 180.0;
    double cosA = cos(a), sinA = sin(a);

    // new canvas = bounding box of the rotated image
    int newW = (int)ceil(fabs(image.width * cosA) + fabs(image.height * sinA));
    int newH = (int)ceil(fabs(image.width * sinA) + fabs(image.height * cosA));

    double scx = (image.width - 1) / 2.0, scy = (image.height - 1) / 2.0; // source center
    double ocx = (newW - 1) / 2.0, ocy = (newH - 1) / 2.0;                // output center

    Image result(newW, newH);

    for (int y = 0; y < newH; ++y)
    {
        for (int x = 0; x < newW; ++x)
        {
            double dx = x - ocx, dy = y - ocy;

            // inverse rotation: where did this output pixel come from?
            int sx = (int)round(dx * cosA + dy * sinA + scx);
            int sy = (int)round(-dx * sinA + dy * cosA + scy);

            bool inside = (sx >= 0 && sx < image.width && sy >= 0 && sy < image.height);
            for (int c = 0; c < 3; ++c)
            {
                result(x, y, c) = inside ? image(sx, sy, c) : (unsigned char)fill;
            }
        }
    }
    image = result;
}

void RotateArbitrary(Image &image)
{
    double degrees;
    cout << "Enter the clockwise rotation angle in degrees (" << -360.0 << " to " << 360.0 << "): ";
    while (!(cin >> degrees) || degrees < -360.0 || degrees > 360.0)
    {
        cout << "Invalid input! Enter a value from " << -360.0 << " to " << 360.0 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Empty corners color:\n1) Black\n2) White\n";
    int fillChoice;
    cout << "Enter your choice (" << 1 << " to " << 2 << "): ";
    while (!(cin >> fillChoice) || fillChoice < 1 || fillChoice > 2)
    {
        cout << "Invalid input! Enter a value from " << 1 << " to " << 2 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    RotateArbitrary(image, degrees, fillChoice);
}

void RGBShift(Image &image, int offset)
{
    Image result(image.width, image.height);

    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            // each channel of ONE output pixel comes from a DIFFERENT column
            int rx = min(x + offset, image.width - 1);
            int bx = max(x - offset, 0);

            result(x, y, 0) = image(rx, y, 0);
            result(x, y, 1) = image(x, y, 1);
            result(x, y, 2) = image(bx, y, 2);
        }
    }
    image = result;
}

void RGBShift(Image &image)
{
    int offset;
    cout << "Enter the horizontal shift in pixels, negative = opposite direction (" << -50 << " to " << 50 << "): ";
    while (!(cin >> offset) || offset < -50 || offset > 50)
    {
        cout << "Invalid input! Enter a value from " << -50 << " to " << 50 << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    RGBShift(image, offset);
}

void ChromaKey(Image &image, int margin, const string &name)
{
    Image bg;
    try
    {
        bg.loadNewImage(name);
    }
    catch (const exception &)
    {
        cout << "Could not load that image!\n";
        return;
    }

    int replaced = 0;
    for (int y = 0; y < image.height; ++y)
    {
        for (int x = 0; x < image.width; ++x)
        {
            int r = image(x, y, 0);
            int g = image(x, y, 1);
            int b = image(x, y, 2);

            if (g > r + margin && g > b + margin)
            {
                int bx = x * bg.width / image.width;
                int by = y * bg.height / image.height;
                for (int c = 0; c < 3; ++c)
                    image(x, y, c) = bg(bx, by, c);
                ++replaced;
            }
        }
    }

    if (replaced == 0)
        cout << "No green-screen pixels found, the image was not changed.\n";
    else
        cout << replaced << " pixels were replaced.\n";
}

void ChromaKey(Image &image)
{
    int margin;
    cout << "Enter how much greener than red and blue a pixel must be to be replaced (0 to 100): ";
    while (!(cin >> margin) || margin < 0 || margin > 100)
    {
        cout << "Invalid input! Enter a value from 0 to 100: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name;
    cout << "Enter the background image filename: ";
    while (true)
    {
        getline(cin, name);
        try
        {
            Image test;
            test.loadNewImage(name);
            break;
        }
        catch (const exception &)
        {
            cout << "Could not load that image! Enter a valid filename (.png .jpg .bmp .tga): ";
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    ChromaKey(image, margin, name);
}

#ifndef CS213_FILTERS_LIB
int main()
{
    Image image;
    string filename;
    bool isModified = false;

    loadImageSafe(image, filename);

    int choice;
    bool running = true;

    while (running)
    {
        printMenu();
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice)
        {
        case 1:
            Grayscale(image);
            isModified = true;
            break;
        case 2:
            BlackAndWhite(image);
            isModified = true;
            break;
        case 3:
            InvertFilter(image);
            isModified = true;
            break;
        case 4:
            Frame(image);
            isModified = true;
            break;
        case 5:
            flipImage(image);
            isModified = true;
            break;
        case 6:
            rotateImage(image);
            isModified = true;
            break;
        case 7:
            DarkenLightenImage(image);
            isModified = true;
            break;
        case 8:
            Resize(image);
            isModified = true;
            break;
        case 9:
            MergeImage(image);
            isModified = true;
            break;
        case 10:
            DetectEdges(image);
            isModified = true;
            break;
        case 11:
            CropImage(image);
            isModified = true;
            break;
        case 12:
            Blur(image);
            isModified = true;
            break;
        case 13:
            WanoSunlightFix(image);
            isModified = true;
            break;
        case 14:
            TVEffect(image);
            isModified = true;
            break;
        case 15:
            PurpleTint(image);
            isModified = true;
            break;
        case 16:
            Infrared(image);
            isModified = true;
            break;
        case 17:
            SkewImage(image);
            isModified = true;
            break;
        case 18:
            OilPainting(image);
            isModified = true;
            break;
        case 19:
            Sepia(image);
            isModified = true;
            break;
        case 20:
            Contrast(image);
            isModified = true;
            break;
        case 21:
            Gamma(image);
            isModified = true;
            break;
        case 22:
            Saturation(image);
            isModified = true;
            break;
        case 23:
            Posterize(image);
            isModified = true;
            break;
        case 24:
            Solarize(image);
            isModified = true;
            break;
        case 25:
            WarmCoolTint(image);
            isModified = true;
            break;
        case 26:
            Duotone(image);
            isModified = true;
            break;
        case 27:
            SelectiveColor(image);
            isModified = true;
            break;
        case 28:
            NightVision(image);
            isModified = true;
            break;
        case 29:
            HeatMap(image);
            isModified = true;
            break;
        case 30:
            Noise(image);
            isModified = true;
            break;
        case 31:
            Vignette(image);
            isModified = true;
            break;
        case 32:
            Pixelate(image);
            isModified = true;
            break;
        case 33:
            HistogramEqualization(image);
            isModified = true;
            break;
        case 34:
            Sharpen(image);
            isModified = true;
            break;
        case 35:
            Emboss(image);
            isModified = true;
            break;
        case 36:
            MotionBlur(image);
            isModified = true;
            break;
        case 37:
            MedianFilter(image);
            isModified = true;
            break;
        case 38:
            PencilSketch(image);
            isModified = true;
            break;
        case 39:
            Cartoon(image);
            isModified = true;
            break;
        case 40:
            Bloom(image);
            isModified = true;
            break;
        case 41:
            MirrorKaleidoscope(image);
            isModified = true;
            break;
        case 42:
            Wave(image);
            isModified = true;
            break;
        case 43:
            Swirl(image);
            isModified = true;
            break;
        case 44:
            Fisheye(image);
            isModified = true;
            break;
        case 45:
            RotateArbitrary(image);
            isModified = true;
            break;
        case 46:
            RGBShift(image);
            isModified = true;
            break;
        case 47:
            ChromaKey(image);
            isModified = true;
            break;
        case 48:
            askToSaveIfModified(image, filename, isModified);
            if (loadImageSafe(image, filename))
            {
                isModified = false;
            }
            break;
        case 49:
            if (saveImageSafe(image, filename))
            {
                isModified = false;
            }
            break;
        case 0:
            askToSaveIfModified(image, filename, isModified);
            running = false;
            break;
        default:
            cout << "Invalid choice\n";
        }
    }

    return 0;
}

#endif
