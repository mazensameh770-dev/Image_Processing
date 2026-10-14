/*
========================================================================================
Faculty of Computers and Artificial Intelligence - Cairo University
CS213: Object-Oriented Programming (Fall 2026)
Assignment #1 - Part 2 (Beast Level: 18 Filters + Graphical User Interface)
Under Supervision of: Dr. Mohammad El-Ramly

Program Description:
This application provides a comprehensive Interactive Graphical User Interface (GUI)
for image processing, built using Dear ImGui, GLFW, and OpenGL 3.
It supports full image loading and saving (JPG, PNG, BMP, TGA) along with an interactive
visual workspace featuring real-time parameter tweaking for 18 distinct filters.

Team Members & Work Breakdown:
1. Mazen Sameh     - ID: 20250523 - S1, S2   - Filters: 1, 5, 9, 13, 17, 18 + Menu
2. Marwan Yahia    - ID: 20250631 - S19, S20 - Filters: 2, 6, 10, 14
3. Moaz Nasser     - ID: 20250653 - S35, S36 - Filters: 3, 7, 11, 15
4. Aabed Yasser    - ID: 20251217 - S35, S36 - Filters: 4, 8, 12, 16 + GUI Integration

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

// GLFW and OpenGL
#include <GLFW/glfw3.h>

// ImGui
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// Image Class
#include "Image_Class.h"

using namespace std;

// Helper function to create/update OpenGL texture from Image
static GLuint LoadTextureFromImage(const Image& img) {
    GLuint textureID = 0;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, img.width, img.height, 0, GL_RGB, GL_UNSIGNED_BYTE, img.imageData);

    return textureID;
}

static void UpdateTexture(GLuint textureID, const Image& img) {
    glBindTexture(GL_TEXTURE_2D, textureID);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, img.width, img.height, 0, GL_RGB, GL_UNSIGNED_BYTE, img.imageData);
}

// ==========================================
// 18 FILTERS IMPLEMENTATION
// ==========================================

void Grayscale(Image& image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            unsigned int avg = 0;
            for (int k = 0; k < 3; ++k) {
                avg += image(i, j, k);
            }
            avg /= 3;
            image(i, j, 0) = avg;
            image(i, j, 1) = avg;
            image(i, j, 2) = avg;
        }
    }
}

void BlackAndWhite(Image& image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            float GrayAvg = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3.0f;
            if (GrayAvg >= 128) {
                image(i, j, 0) = 255; image(i, j, 1) = 255; image(i, j, 2) = 255;
            }
            else {
                image(i, j, 0) = 0; image(i, j, 1) = 0; image(i, j, 2) = 0;
            }
        }
    }
}

void InvertFilter(Image& image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < 3; ++k) {
                image(i, j, k) = 255 - image(i, j, k);
            }
        }
    }
}

void Frame(Image& image, int choice, int R, int G, int B) {
    int border = max(image.width, image.height) / 20;
    if (border < 10) border = 10;

    Image framed(image.width + 2 * border, image.height + 2 * border);

    if (choice == 1) {
        for (int x = 0; x < framed.width; x++) {
            for (int y = 0; y < framed.height; y++) {
                framed(x, y, 0) = R; framed(x, y, 1) = G; framed(x, y, 2) = B;
            }
        }
    }
    else if (choice == 2) {
        int innerBorder = border / 4;
        if (innerBorder < 2) innerBorder = 2;

        for (int x = 0; x < framed.width; x++) {
            for (int y = 0; y < framed.height; y++) {
                if (x >= border - innerBorder && x < framed.width - (border - innerBorder) &&
                    y >= border - innerBorder && y < framed.height - (border - innerBorder)) {
                    framed(x, y, 0) = 255; framed(x, y, 1) = 255; framed(x, y, 2) = 255;
                }
                else {
                    framed(x, y, 0) = R; framed(x, y, 1) = G; framed(x, y, 2) = B;
                }
            }
        }
    }

    for (int x = 0; x < image.width; x++) {
        for (int y = 0; y < image.height; y++) {
            for (int c = 0; c < image.channels; c++)
                framed(x + border, y + border, c) = image(x, y, c);
        }
    }
    image = framed;
}

void flipImage(Image& image, int choice) {
    if (choice == 1) { // Horizontal Flip
        for (int i = 0; i < image.width / 2; ++i) {
            for (int j = 0; j < image.height; ++j) {
                for (int k = 0; k < 3; ++k) {
                    swap(image(i, j, k), image(image.width - i - 1, j, k));
                }
            }
        }
    }
    else if (choice == 2) { // Vertical Flip
        for (int i = 0; i < image.width; ++i) {
            for (int j = 0; j < image.height / 2; ++j) {
                for (int k = 0; k < 3; ++k) {
                    swap(image(i, j, k), image(i, image.height - j - 1, k));
                }
            }
        }
    }
}

void rotateImage(Image& image, int choice) {
    int old_width = image.width;
    int old_height = image.height;

    if (choice == 90) {
        Image rotated(old_height, old_width);
        for (int i = 0; i < old_width; ++i) {
            for (int j = 0; j < old_height; ++j) {
                int new_x = old_height - 1 - j;
                int new_y = i;
                for (int k = 0; k < 3; ++k) rotated(new_x, new_y, k) = image(i, j, k);
            }
        }
        image = rotated;
    }
    else if (choice == 180) {
        Image rotated(old_width, old_height);
        for (int i = 0; i < old_width; ++i) {
            for (int j = 0; j < old_height; ++j) {
                int new_x = old_width - 1 - i;
                int new_y = old_height - 1 - j;
                for (int k = 0; k < 3; ++k) rotated(new_x, new_y, k) = image(i, j, k);
            }
        }
        image = rotated;
    }
    else if (choice == 270) {
        Image rotated(old_height, old_width);
        for (int i = 0; i < old_width; ++i) {
            for (int j = 0; j < old_height; ++j) {
                int new_x = j;
                int new_y = old_width - 1 - i;
                for (int k = 0; k < 3; ++k) rotated(new_x, new_y, k) = image(i, j, k);
            }
        }
        image = rotated;
    }
}

void DarkenLightenImage(Image& image, float percentage) {
    if (percentage > 100 || percentage < -100) return;
    percentage /= 100.0f;

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < 3; ++k) {
                float val = image(i, j, k) * (1.0f + percentage);
                image(i, j, k) = static_cast<unsigned char>(std::clamp(val, 0.0f, 255.0f));
            }
        }
    }
}

void Resize(Image& image, int newW, int newH) {
    if (newW <= 0 || newH <= 0) return;
    Image resized(newW, newH);
    float scaleX = (float)image.width / newW;
    float scaleY = (float)image.height / newH;

    for (int x = 0; x < newW; x++) {
        for (int y = 0; y < newH; y++) {
            int srcX = min((int)(x * scaleX), image.width - 1);
            int srcY = min((int)(y * scaleY), image.height - 1);
            for (int c = 0; c < image.channels; c++) {
                resized(x, y, c) = image(srcX, srcY, c);
            }
        }
    }
    image = resized;
}

void MergeImage(Image& image, const string& filename, int sizeChoice) {
    try {
        Image secondImage(filename);
        if (image.width == secondImage.width && image.height == secondImage.height) {
            for (int i = 0; i < image.width; ++i) {
                for (int j = 0; j < image.height; ++j) {
                    for (int k = 0; k < 3; ++k) {
                        image(i, j, k) = (image(i, j, k) + secondImage(i, j, k)) / 2;
                    }
                }
            }
        }
        else {
            if (sizeChoice == 1) {
                int maxW = max(image.width, secondImage.width);
                int maxH = max(image.height, secondImage.height);
                Image mergedImage(maxW, maxH);
                for (int i = 0; i < maxW; ++i) {
                    for (int j = 0; j < maxH; ++j) {
                        int firstImage_i = i * image.width / maxW;
                        int firstImage_j = j * image.height / maxH;
                        int secondImage_i = i * secondImage.width / maxW;
                        int secondImage_j = j * secondImage.height / maxH;
                        for (int k = 0; k < 3; ++k) {
                            mergedImage(i, j, k) = (image(firstImage_i, firstImage_j, k) + secondImage(secondImage_i, secondImage_j, k)) / 2;
                        }
                    }
                }
                image = mergedImage;
            }
            else if (sizeChoice == 2) {
                int minW = min(image.width, secondImage.width);
                int minH = min(image.height, secondImage.height);
                Image mergedImage(minW, minH);
                for (int i = 0; i < minW; ++i) {
                    for (int j = 0; j < minH; ++j) {
                        for (int k = 0; k < 3; ++k) {
                            mergedImage(i, j, k) = (image(i, j, k) + secondImage(i, j, k)) / 2;
                        }
                    }
                }
                image = mergedImage;
            }
        }
    }
    catch (...) {}
}

void DetectEdges(Image& image) {
    int width = image.width;
    int height = image.height;
    Image grayImage(width, height);
    Image edgeImage(width, height);

    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < height; ++j) {
            float gray = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3.0f;
            grayImage(i, j, 0) = gray; grayImage(i, j, 1) = gray; grayImage(i, j, 2) = gray;
        }
    }

    for (int i = 0; i < width - 1; ++i) {
        for (int j = 0; j < height; ++j) {
            int current = grayImage(i, j, 0);
            int next = grayImage(i + 1, j, 0);
            int difference = abs(current - next);
            if (difference > 30) {
                edgeImage(i, j, 0) = 0; edgeImage(i, j, 1) = 0; edgeImage(i, j, 2) = 0;
            }
            else {
                edgeImage(i, j, 0) = 255; edgeImage(i, j, 1) = 255; edgeImage(i, j, 2) = 255;
            }
        }
    }
    for (int j = 0; j < height; ++j) {
        edgeImage(width - 1, j, 0) = 255; edgeImage(width - 1, j, 1) = 255; edgeImage(width - 1, j, 2) = 255;
    }
    image = edgeImage;
}

void CropImage(Image& image, int x, int y, int width, int height) {
    if (x < 0 || y < 0 || x >= image.width || y >= image.height) return;
    if (width <= 0 || height <= 0) return;
    if (width > image.width - x || height > image.height - y) return;

    Image croppedImage(width, height);
    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < height; ++j) {
            int sourceX = x + i;
            int sourceY = y + j;
            for (int k = 0; k < 3; ++k) {
                croppedImage(i, j, k) = image(sourceX, sourceY, k);
            }
        }
    }
    image = croppedImage;
}

void Blur(Image& image) {
    Image temp(image.width, image.height);
    int radius = 3;
    for (int x = 0; x < image.width; x++) {
        for (int y = 0; y < image.height; y++) {
            int R = 0, G = 0, B = 0, counter = 0;
            for (int i = -radius; i <= radius; i++) {
                for (int j = -radius; j <= radius; j++) {
                    int newX = x + i, newY = y + j;
                    if (newX >= 0 && newX < image.width && newY >= 0 && newY < image.height) {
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
}

void WanoSunlightFix(Image& image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            int newR = std::clamp(static_cast<int>(image(i, j, 0) * 1.2), 0, 255);
            int newG = std::clamp(static_cast<int>(image(i, j, 1) * 1.1), 0, 255);
            int newB = std::clamp(static_cast<int>(image(i, j, 2) * 0.9), 0, 255);
            image(i, j, 0) = static_cast<unsigned char>(newR);
            image(i, j, 1) = static_cast<unsigned char>(newG);
            image(i, j, 2) = static_cast<unsigned char>(newB);
        }
    }
}

void TVEffect(Image& image) {
    int centerX = image.width / 2;
    int centerY = image.height / 2;
    for (int y = 0; y < image.height; y++) {
        int lineNoise = rand() % 70 - 35;
        bool darkLine = (rand() % 7 == 0);
        for (int x = 0; x < image.width; x++) {
            int noise = rand() % 120 - 60;
            int effect = noise + lineNoise;
            if (darkLine) effect -= 30;
            double dx = (double)(x - centerX) / centerX;
            double dy = (double)(y - centerY) / centerY;
            double distance = sqrt(dx * dx + dy * dy);
            int vignette = (distance > 0.55) ? (int)((distance - 0.55) * 100) : 0;
            for (int c = 0; c < 3; c++) {
                int pxl = image.getPixel(x, y, c);
                int newPixel = std::clamp(pxl + effect - vignette, 0, 255);
                image.setPixel(x, y, c, newPixel);
            }
        }
    }
}

void PurpleTint(Image& image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            int newR = std::clamp(static_cast<int>(image(i, j, 0) * 1.19), 0, 255);
            int newG = std::clamp(static_cast<int>(image(i, j, 1) * 0.8), 0, 255);
            int newB = std::clamp(static_cast<int>(image(i, j, 2) * 1.2), 0, 255);
            image(i, j, 0) = static_cast<unsigned char>(newR);
            image(i, j, 1) = static_cast<unsigned char>(newG);
            image(i, j, 2) = static_cast<unsigned char>(newB);
        }
    }
}

void Infrared(Image& image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            unsigned int avg = 0;
            for (int k = 0; k < 3; ++k) avg += image(i, j, k);
            avg /= 3;
            image(i, j, 0) = 255;
            image(i, j, 1) = 255 - avg;
            image(i, j, 2) = 255 - avg;
        }
    }
}

void SkewImage(Image& image, double angleDegree) {
    double rad = angleDegree * 3.14159265358979323846 / 180.0;
    double tanVal = tan(rad);
    int newWidth = image.width + abs((int)(image.height * tanVal));
    if (newWidth <= 0) newWidth = image.width;

    Image skewed(newWidth, image.height);
    for (int x = 0; x < newWidth; ++x) {
        for (int y = 0; y < image.height; ++y) {
            for (int c = 0; c < 3; ++c) skewed(x, y, c) = 255;
        }
    }

    for (int y = 0; y < image.height; ++y) {
        int shift = (int)(y * tanVal);
        for (int x = 0; x < image.width; ++x) {
            int newX = x + shift;
            if (newX >= 0 && newX < newWidth) {
                for (int c = 0; c < 3; ++c) skewed(newX, y, c) = image(x, y, c);
            }
        }
    }
    image = skewed;
}

void OilPainting(Image& image, int radius, int intensityLevels) {
    if (radius < 1) radius = 1;
    if (radius > 10) radius = 10;
    if (intensityLevels < 2) intensityLevels = 2;
    if (intensityLevels > 20) intensityLevels = 20;

    Image result(image.width, image.height);
    for (int x = 0; x < image.width; ++x) {
        for (int y = 0; y < image.height; ++y) {
            int intensityCount[21] = { 0 };
            int sumR[21] = { 0 }, sumG[21] = { 0 }, sumB[21] = { 0 };

            for (int i = -radius; i <= radius; ++i) {
                for (int j = -radius; j <= radius; ++j) {
                    int nx = x + i, ny = y + j;
                    if (nx >= 0 && nx < image.width && ny >= 0 && ny < image.height) {
                        int r = image(nx, ny, 0);
                        int g = image(nx, ny, 1);
                        int b = image(nx, ny, 2);
                        int curIntensity = ((r + g + b) / 3) * intensityLevels / 255;
                        curIntensity = std::clamp(curIntensity, 0, intensityLevels - 1);

                        intensityCount[curIntensity]++;
                        sumR[curIntensity] += r;
                        sumG[curIntensity] += g;
                        sumB[curIntensity] += b;
                    }
                }
            }

            int maxCount = 0, maxIndex = 0;
            for (int k = 0; k < intensityLevels; ++k) {
                if (intensityCount[k] > maxCount) {
                    maxCount = intensityCount[k];
                    maxIndex = k;
                }
            }

            if (maxCount > 0) {
                result(x, y, 0) = sumR[maxIndex] / maxCount;
                result(x, y, 1) = sumG[maxIndex] / maxCount;
                result(x, y, 2) = sumB[maxIndex] / maxCount;
            }
            else {
                result(x, y, 0) = image(x, y, 0);
                result(x, y, 1) = image(x, y, 1);
                result(x, y, 2) = image(x, y, 2);
            }
        }
    }
    image = result;
}

// ==========================================
// MAIN APPLICATION & GUI LOOP
// ==========================================

int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* window = glfwCreateWindow(1400, 850, "CS213 - 18 Filters GUI Studio", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    string defaultFile = "luffy.jpg";
    Image originalImage;
    string statusMessage;
    try {
        originalImage = Image(defaultFile);
        statusMessage = "Loaded " + defaultFile + " successfully!";
    }
    catch (...) {
        // Fallback default image in case luffy.jpg is not found at startup
        originalImage = Image(800, 600);
        for (int x = 0; x < 800; ++x) {
            for (int y = 0; y < 600; ++y) {
                originalImage(x, y, 0) = 45;
                originalImage(x, y, 1) = 45;
                originalImage(x, y, 2) = 55;
            }
        }
        statusMessage = "Ready. Please specify an image path and click 'Load Image'.";
    }
    Image currentImage = originalImage;
    GLuint textureID = LoadTextureFromImage(currentImage);

    char loadBuffer[256] = "luffy.jpg";
    char saveBuffer[256] = "output.jpg";
    char mergeBuffer[256] = "samurai.jpg";

    // Interactive Parameter States
    int frameChoice = 1;
    float frameColor[3] = { 0.0f, 0.0f, 0.0f };
    int flipChoice = 1;
    static int rotateChoiceIdx = 0;
    const char* rotateOptions[] = { "90 Degrees", "180 Degrees", "270 Degrees" };
    int angles[] = { 90, 180, 270 };
    float darkenFactor = 20.0f; // percentage
    int resizeW = currentImage.width;
    int resizeH = currentImage.height;
    int mergeMode = 1;
    int cropX = 0, cropY = 0, cropW = 100, cropH = 100;
    float skewAngle = 20.0f;
    int oilRadius = 4;
    int oilIntensity = 10;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Left Panel: Controls & 18 Filters
        ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(430, 830), ImGuiCond_FirstUseEver);
        ImGui::Begin("Filter Controls (1-18)");

        ImGui::TextColored(ImVec4(0.2f, 0.8f, 1.0f, 1.0f), "Image Information");
        ImGui::Text("Dimensions: %d x %d px | Channels: %d", currentImage.width, currentImage.height, currentImage.channels);
        ImGui::Separator();

        // File I/O
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "File Management");
        ImGui::InputText("Load Path", loadBuffer, IM_ARRAYSIZE(loadBuffer));
        if (ImGui::Button("Load Image", ImVec2(195, 25))) {
            try {
                originalImage = Image(loadBuffer);
                currentImage = originalImage;
                UpdateTexture(textureID, currentImage);
                resizeW = currentImage.width;
                resizeH = currentImage.height;
                statusMessage = string("Loaded: ") + loadBuffer;
            }
            catch (...) { statusMessage = "Error loading image file!"; }
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset Original", ImVec2(195, 25))) {
            currentImage = originalImage;
            UpdateTexture(textureID, currentImage);
            resizeW = currentImage.width;
            resizeH = currentImage.height;
            statusMessage = "Reset to original image.";
        }

        ImGui::InputText("Save Path", saveBuffer, IM_ARRAYSIZE(saveBuffer));
        if (ImGui::Button("Save Image", ImVec2(195, 25))) {
            try {
                currentImage.saveImage(saveBuffer);
                statusMessage = string("Saved to: ") + saveBuffer;
            }
            catch (...) { statusMessage = "Error saving image!"; }
        }

        ImGui::Separator();

        // Scrollable Region for the 18 Filters
        ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.4f, 1.0f), "Filters 1 to 18");
        ImGui::BeginChild("FilterScrollRegion", ImVec2(0, 430), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);

        // 1. Grayscale
        if (ImGui::Button("1) Grayscale", ImVec2(185, 25))) {
            Grayscale(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied Grayscale.";
        }
        ImGui::SameLine();
        // 2. Black and White
        if (ImGui::Button("2) Black & White", ImVec2(185, 25))) {
            BlackAndWhite(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied Black & White.";
        }

        // 3. Invert Filter
        if (ImGui::Button("3) Invert Filter", ImVec2(185, 25))) {
            InvertFilter(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied Invert Filter.";
        }
        ImGui::SameLine();
        // 4. Add Frame (Mapped to filter 4)
        if (ImGui::Button("4) Add Frame", ImVec2(185, 25))) {
            Frame(currentImage, frameChoice, (int)(frameColor[0] * 255), (int)(frameColor[1] * 255), (int)(frameColor[2] * 255));
            UpdateTexture(textureID, currentImage);
            resizeW = currentImage.width;
            resizeH = currentImage.height;
            statusMessage = "Applied Frame.";
        }
        ImGui::RadioButton("Simple", &frameChoice, 1); ImGui::SameLine();
        ImGui::RadioButton("Fancy", &frameChoice, 2);
        ImGui::ColorEdit3("Frame RGB", frameColor);

        ImGui::Separator();

        // 5. Flip Image
        if (ImGui::Button("5) Flip Image", ImVec2(185, 25))) {
            flipImage(currentImage, flipChoice); UpdateTexture(textureID, currentImage); statusMessage = "Applied Flip.";
        }
        ImGui::SameLine();
        // 6. Rotate Image
        if (ImGui::Button("6) Rotate Image", ImVec2(185, 25))) {
            int selectedAngle = angles[rotateChoiceIdx];
            rotateImage(currentImage, selectedAngle);
            UpdateTexture(textureID, currentImage);
            resizeW = currentImage.width;
            resizeH = currentImage.height;
            statusMessage = "Applied Rotation (" + to_string(selectedAngle) + " deg).";
        }
        ImGui::RadioButton("H-Flip", &flipChoice, 1); ImGui::SameLine(); ImGui::RadioButton("V-Flip", &flipChoice, 2);
        ImGui::SetNextItemWidth(140);
        ImGui::Combo("Angle", &rotateChoiceIdx, rotateOptions, IM_ARRAYSIZE(rotateOptions));

        ImGui::Separator();

        // 7. Darken/Lighten Image
        ImGui::SliderFloat("Darken/Lighten %", &darkenFactor, -100.0f, 100.0f);
        if (ImGui::Button("7) Apply Darken/Lighten", ImVec2(185, 25))) {
            DarkenLightenImage(currentImage, darkenFactor); UpdateTexture(textureID, currentImage); statusMessage = "Applied Darken/Lighten.";
        }
        ImGui::SameLine();
        // 8. Resize Image
        if (ImGui::Button("8) Resize Image", ImVec2(185, 25))) {
            Resize(currentImage, resizeW, resizeH); UpdateTexture(textureID, currentImage); statusMessage = "Resized image.";
        }
        ImGui::InputInt("Width", &resizeW);
        ImGui::InputInt("Height", &resizeH);

        ImGui::Separator();

        // 9. Merge Image
        ImGui::InputText("Merge Image File", mergeBuffer, IM_ARRAYSIZE(mergeBuffer));
        ImGui::RadioButton("Max Size", &mergeMode, 1); ImGui::SameLine(); ImGui::RadioButton("Overlap", &mergeMode, 2);
        if (ImGui::Button("9) Merge Image", ImVec2(185, 25))) {
            MergeImage(currentImage, mergeBuffer, mergeMode); UpdateTexture(textureID, currentImage); statusMessage = "Merged image.";
        }
        ImGui::SameLine();
        // 10. Detect Image Edges
        if (ImGui::Button("10) Detect Edges", ImVec2(185, 25))) {
            DetectEdges(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied Edge Detection.";
        }

        ImGui::Separator();

        // 11. Crop Image
        if (ImGui::Button("11) Crop Image", ImVec2(185, 25))) {
            CropImage(currentImage, cropX, cropY, cropW, cropH);
            UpdateTexture(textureID, currentImage);
            resizeW = currentImage.width;
            resizeH = currentImage.height;
            statusMessage = "Cropped image.";
        }
        ImGui::SameLine();
        // 12. Blur Image
        if (ImGui::Button("12) Blur Image", ImVec2(185, 25))) {
            Blur(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied Blur.";
        }
        ImGui::InputInt("Crop X", &cropX); ImGui::InputInt("Crop Y", &cropY);
        ImGui::InputInt("Crop W", &cropW); ImGui::InputInt("Crop H", &cropH);

        ImGui::Separator();

        // 13. Wano sunlight fix
        if (ImGui::Button("13) Wano Sunlight Fix", ImVec2(185, 25))) {
            WanoSunlightFix(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied Wano Sunlight Fix.";
        }
        ImGui::SameLine();
        // 14. Olt Tv Image
        if (ImGui::Button("14) TV Effect", ImVec2(185, 25))) {
            TVEffect(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied TV Effect.";
        }

        // 15. Purple Tint
        if (ImGui::Button("15) Purple Tint", ImVec2(185, 25))) {
            PurpleTint(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied Purple Tint.";
        }
        ImGui::SameLine();
        // 16. Infrared photography
        if (ImGui::Button("16) Infrared", ImVec2(185, 25))) {
            Infrared(currentImage); UpdateTexture(textureID, currentImage); statusMessage = "Applied Infrared Filter.";
        }

        // 17. Image Skewing
        ImGui::SliderFloat("Skew Angle", &skewAngle, -60.0f, 60.0f);
        if (ImGui::Button("17) Apply Skew", ImVec2(185, 25))) {
            SkewImage(currentImage, skewAngle);
            UpdateTexture(textureID, currentImage);
            resizeW = currentImage.width;
            resizeH = currentImage.height;
            statusMessage = "Applied Skew.";
        }
        ImGui::SameLine();
        // 18. Oil painting
        if (ImGui::Button("18) Oil Painting", ImVec2(185, 25))) {
            OilPainting(currentImage, oilRadius, oilIntensity); UpdateTexture(textureID, currentImage); statusMessage = "Applied Oil Painting.";
        }
        ImGui::SliderInt("Radius", &oilRadius, 1, 10);
        ImGui::SliderInt("Intensity", &oilIntensity, 2, 20);

        ImGui::EndChild(); // End Scroll Region

        ImGui::Separator();
        ImGui::Text("Status: %s", statusMessage.c_str());
        ImGui::End();

        // Right Panel: Image Display Viewport
        ImGui::SetNextWindowPos(ImVec2(450, 10), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(930, 830), ImGuiCond_FirstUseEver);
        ImGui::Begin("Image Viewport");

        ImVec2 avail = ImGui::GetContentRegionAvail();
        float aspect = (float)currentImage.width / (float)currentImage.height;
        float renderW = avail.x;
        float renderH = renderW / aspect;
        if (renderH > avail.y) {
            renderH = avail.y;
            renderW = renderH * aspect;
        }

        ImGui::Image((void*)(intptr_t)textureID, ImVec2(renderW, renderH));
        ImGui::End();

        // Rendering OpenGL
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    glDeleteTextures(1, &textureID);
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}