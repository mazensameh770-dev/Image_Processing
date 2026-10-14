========================================================================================
Faculty of Computers and Artificial Intelligence - Cairo University
CS213: Object-Oriented Programming (Fall 2026)
Assignment #1 - Part 2: Beast Level (18 Filters + Graphical User Interface)
Under Supervision of: Dr. Mohammad El-Ramly
========================================================================================

1. TEAM MEMBERS & WORK BREAKDOWN
----------------------------------------------------------------------------------------
- Mazen Sameh     | ID: 20250523 | Section: S1, S2   | Filters: 1, 5, 9, 13, 17, 18 + Menu
- Marwan Yahia    | ID: 20250631 | Section: S19, S20 | Filters: 2, 6, 10, 14
- Moaz Nasser     | ID: 20250653 | Section: S35, S36 | Filters: 3, 7, 11, 15
- Aabed Yasser    | ID: 20251217 | Section: S35, S36 | Filters: 4, 8, 12, 16 + GUI Integration

GitHub Repository: https://github.com/mazensameh770-dev/Image_Processing
Video Demo Link:   https://youtu.be/kShxfKF6yW8
Shared Document:   https://1drv.ms/w/c/0cee5b01585f8e17/IQDLkHIFrkXmRKeHkVJfaaWDAer2iIFgBY0n5Pf5HGNC1mI?e=KkRUWG

2. TOOLS & ENVIRONMENT VERSIONS
----------------------------------------------------------------------------------------
- Operating System: Windows 10 / 11 (64-bit)
- Language & Standard: C++17 (ISO/IEC 14882:2017)
- Compiler: GCC / MinGW-w64 15.2.0 (or Visual Studio MSVC 2022/2026)
- Build System: CMake 3.16+ (tested with CMake 4.3.1 / Ninja 1.12)
- GUI Framework: Dear ImGui v1.91 (Docking/Viewport support)
- Windowing & Context: GLFW 3.4 (Static library built from source)
- Graphics API: OpenGL 3.0 / GLAD / WGL
- Image Handling: stb_image & stb_image_write via Image_Class.h


3. PROJECT DIRECTORY STRUCTURE
----------------------------------------------------------------------------------------
Image_Processing/
├── CMakeLists.txt         # Project CMake build configuration file
├── gui_main.cpp           # Main source file for the 18 Filters GUI Application
├── CS213_A1_Part2_*.cpp   # Main source file for the CLI Console Application
├── Image_Class.h          # Core 24-bit RGB Image representation matrix class
├── stb_image.h            # Lightweight single-header image decoder library
├── stb_image_write.h      # Lightweight single-header image encoder library
├── imgui/                 # Dear ImGui library sources and OpenGL/GLFW backends
├── glfw-3.4/              # GLFW 3.4 source code tree
├── README.txt             # Setup, build, and execution instructions (this file)
└── LINKS.txt              # Public links to video presentation and shared document


4. HOW TO COMPILE AND RUN THE CODE
----------------------------------------------------------------------------------------
METHOD A: using the main Application
1. open the folder Image Processing
2. Open the folder build 
3. open the ImageGUI.exe

METHOD B: Using CMake & Ninja / MinGW (Recommended & Tested)
1. Open terminal (PowerShell or Command Prompt) in the project directory.
2. Generate build files:
      cmake -B build -G "Ninja"
   (Or if using Visual Studio generator):
      cmake -B build
3. Compile the executable:
      cmake --build build --config Release
4. Run the GUI:
      .\build\ImageGUI.exe

METHOD C: Running the Terminal CLI Version
1. Open terminal in the project directory.
2. Compile using g++:
      g++ -std=c++17 -O2 CS213_A1_Part2_*.cpp -o ImageCLI.exe
3. Run the CLI:
      .\ImageCLI.exe


5. FEATURES & GUI USAGE GUIDE
----------------------------------------------------------------------------------------
- Two-Panel Workspace:
  * Left Panel: Complete controls for loading, resetting, and saving images,
    plus interactive controls and sliders for all 18 filters.
  * Right Panel: Live hardware-accelerated OpenGL Image Viewport with automatic
    aspect-ratio preservation.
- Supported File Formats: .jpg, .jpeg, .png, .bmp, .tga
- Real-Time Interactive Tweaking:
  * Add Frame: Choose Simple or Fancy frame, pick RGB colors visually.
  * Rotate: Rotate 90, 180, or 270 degrees clockwise with a single click.
  * Flip: Horizontal or Vertical axis mirroring.
  * Darken/Lighten: Continuous slider from -100% to +100%.
  * Resize: Enter custom target Width & Height.
  * Merge: Merge with a second image in either proportional scaling or overlap mode.
  * Crop: Set X, Y offset and crop Width/Height.
  * Skew Image (Beast Level): Live angle slider (-60 to +60 degrees).
  * Oil Painting (Beast Level): Adjustable brush radius (1-10) and intensity levels (2-20).
========================================================================================
