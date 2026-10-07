/*
team members:-  
Mazen Sameh     ID: 20250523    Filters: 1, 5, 9,  13, 17, 18 Menu Maker S1 & S2
Marwan Yahia    ID: 20250631    Filters: 2, 6, 10, 14  S19 & S20
Moaz Nasser     ID: 20250653    Filters: 3, 7, 11, 15  S35 & S36
Aabed Yasser    ID: 20251217    Filters: 4, 8, 12, 16  S35 & S36
*/
#include <iostream>
#include <utility>
#include <algorithm>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <cmath>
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
    cout << "19) Load New Image\n";
    cout << "20) Save Image\n";
    cout << "0) Exit\n";
    cout << "Enter your choice: ";
}


bool loadImageSafe(Image &image, string &currentFilename)
{
    while (true)
    {
        cout << "Enter image filename to load: ";
        if (!(cin >> currentFilename))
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

    int border = max(image.width, image.height) / 20;
    if (border < 10)
        border = 10;

    Image framed(image.width + 2 * border, image.height + 2 * border);

    if (choice == 1)
    {
        int R, G, B;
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
        int R, G, B;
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
void rotateImage(Image &image) // sixth filter (Marwan)
{
    int choice;
    cout << "Enter rotation angle (90, 180, 270): ";
    cin >> choice;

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
            if (!(cin >> choice))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choice = 0;
            }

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

    if (x < 0 || y < 0 || x >= image.width || y >= image.height) // validates that the coordinates isn't negative and in the image's dimension
    {
        cout << "Start point outside image.\n";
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

    int choice;
    cout << "1) Save\n";
    cout << "2) Save as a copy\n";
    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = 0;
    }

    if (choice == 1)
    {
        image = croppedImage;
        return;
    }
    else if (choice == 2)
    {
        string filename;
        cout << "Enter filename to save: ";
        if (!(cin >> filename))
        {
            cout << "Invalid filename!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        croppedImage.saveImage(filename);
        return;
    }
    else
    {
        cout << "Invalid choice, returning original image unchanged.\n";
        return;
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
    if (radius < 1) radius = 1;
    if (radius > 10) radius = 10;

    cout << "Enter intensity levels (2 to 20, default 10): ";
    if (!(cin >> intensityLevels))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        intensityLevels = 10;
    }
    if (intensityLevels < 2) intensityLevels = 2;
    if (intensityLevels > 20) intensityLevels = 20;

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
            askToSaveIfModified(image, filename, isModified);
            if (loadImageSafe(image, filename))
            {
                isModified = false;
            }
            break;
        case 20:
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
