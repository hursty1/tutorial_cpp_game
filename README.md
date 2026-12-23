# C++ Game Template

## Set up VS Code on Windows

1. Install Visual Studio with **Desktop development with C++**, including CMake tools.
2. Install Microsoft's **C/C++** and **CMake Tools** extensions in VS Code. Open the project folder.
3. Press **Ctrl+Shift+P** and run **CMake: Select a Kit**. Choose Visual Studio **amd64**.
4. Run **CMake: Select Variant** → **Debug**, then **CMake: Configure**.

## Name your game

In [CMakeLists.txt](CMakeLists.txt), change `project(mygame)` to your game's name, e.g. `project(SpaceShooter)`. This also names the executable. Leave `PRODUCTION_BUILD` off during development.

Run **CMake: Configure** again, choose your game under **CMake: Set Launch/Debug Target**, then press **F5** to build and debug.
