/*
team members:-  S13,S14
Mazen Sameh     ID: 20250523    Filters: 1, 5, 9,  13 Menu Maker
Marwan Yahia    ID: 20250631    Filters: 2, 6, 10, 14
Moaz Nasser     ID: 20250653    Filters: 3, 7, 11, 15
Aabed Yasser    ID: 20251217    Filters: 4, 8, 12, 16
*/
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
    cout << "17) Load New Image\n";
    cout << "18) Save Image\n";
    cout << "0) Exit\n";
    cout << "Enter your choice: ";
}


bool loadImageSafe(Image &image, string &currentFilename)
{
    while (true)
    {
        cout << "Enter image filename to load: ";
        cin >> currentFilename;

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
    cin >> choice;

    string targetFilename = currentFilename;
    if (choice == 2)
    {
        cout << "Enter new filename (e.g. image.jpg, image.png): ";
        cin >> targetFilename;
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
        cin >> retry;
        if (retry != 'y' && retry != 'Y')
        {
            return false;
        }
        cout << "Enter new filename: ";
        cin >> targetFilename;
    }
}

void askToSaveIfModified(Image &image, string &currentFilename, bool &isModified)
{
    if (isModified)
    {
        cout << "You have unsaved changes. Do you want to save the current image? (y/n): ";
        char ans;
        cin >> ans;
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


void BlackAndWhite (Image &image)// Second filter (Marwan)
{
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            float GrayAvg = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3;
            if(GrayAvg >= 128)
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

void Frame() //4th filter (Aabed)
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
                else if (percentage == 0)
                {
                    return;
                }
                else
                {
                    image(i,j,k) = image(i,j,k) * percentage * -1; // Decreases the brightness by the percentage
                }
            }
        }
    }
}

void Blur() //8th filter (Aabed)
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

Image CropImage(Image &image) // Eleventh Filter (Moaz)
{
    int x, y; // coordinates of the starting point
    int width, height; // the dimension of the cropped image

    cout << "Enter the starting coordinates of the crop (x,y): ";
    cin >> x >> y;

    if (x < 0 || y < 0) // validates that the coordinates isn't negative
    {
        cout << "Start coordinates must be non-negative!\n";
        return image;
    }

    cout << "Enter the dimensions of the cropped image (width & height)";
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

void Resize() //12th filter (Aabed)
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

void Infrared(Image& image) //16th filter (Aabed)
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
    Image image;
    string filename;
    bool isModified = false;

    loadImageSafe(image, filename);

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
            isModified = true;
            break;
        case 2:
            BlackAndWhite(image);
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

            break;
        case 7:
            DarkenLightenImage(image);
            isModified = true;
            break;
        case 8:
            Blur(image);
            isModified = true;
            break;
        case 9:
            MergeImage(image);
            isModified = true;
            break;
        case 10:

            break;
        case 11:
            CropImage(image);
            isModified = true;
            break;
        case 12:
            Resize(image);
            isModified = true;
            break;
        case 13:
            WanoSunlightFix(image);
            isModified = true;
            break;
        case 14:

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
            askToSaveIfModified(image, filename, isModified);
            if (loadImageSafe(image, filename))
            {
                isModified = false;
            }
            break;
        case 18:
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
