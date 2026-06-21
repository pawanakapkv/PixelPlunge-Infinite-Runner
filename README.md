# 🚀 Pixel Plunge: Infinite Runner
<img width="1015" height="762" alt="image" src="https://github.com/user-attachments/assets/700cf0a4-d978-461d-9f7b-c5d39768f4a6" />

**Pixel Plunge** is an arcade-style, 8-bit infinite runner platformer built completely from scratch in C++. 

Instead of relying on commercial game engines like Unity or Unreal, this game runs on a **custom-built 2D Engine and UI Framework** using C++ and SFML. It features a dynamically generated infinite world, custom AABB physics, and mathematical gravity scaling!

---

## 🎮 How to Play (Quick Start)
If you just want to play the game on Windows without compiling any code:
1. Go to the **Releases** section on this GitHub page (or download `CppInfiniteRunner.zip` if provided).
2. Extract the `.zip` folder to your computer.
3. Double-click **`engine.exe`** to launch the game!

### Controls:
* **[ SPACEBAR ]** - Start the game / Jump / Mid-Air Jump!
* **[ ESC ]** - Close the game

### Gameplay:
Survive as long as you can! As you cross distance thresholds, you will level up. **Warning:** Every time you level up, the gravitational pull gets heavier! Use your infinite mid-air jumps carefully to cross the bottomless ocean.

---

## ⚙️ Features & Engineering
This game was built to explore low-level software architecture and Object-Oriented Programming (OOP) in C++:
* **Custom GUI Framework:** Includes base components like `Window`, `Button`, `Panel`, and `CheckBox` built from scratch using polymorphism.
* **O(1) Memory Infinite World:** The chunk-generation algorithm dynamically builds terrain right in front of the camera and culls the world behind the player to keep RAM usage perfectly stable.
* **Custom Font Renderer:** Contains a unified pixel-art renderer that dynamically translates binary string grids (e.g., `100100111` into `L`) into hardware-rendered rectangles, without using `.ttf` font files.
* **Scaling Physics:** Precise bounding-box mathematics prevent wall-climbing exploits and scale gravity dynamically using powers of 2.

---

## 🛠️ How to Build from Source (For Developers)
If you want to modify the game engine or compile the code yourself:

### Prerequisites (Windows)
1. Install [MSYS2](https://www.msys2.org/).
2. Open the MSYS2 UCRT64 terminal and install the MinGW compiler and SFML:
   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml mingw-w64-ucrt-x86_64-make
   ```

### Compiling
1. Clone the repository:
   ```bash
   git clone https://github.com/pawanakapkv/PixelPlunge-Infinite-Runner.git
   cd PixelPlunge-Infinite-Runner
   ```
2. Build the project using the provided `Makefile`:
   ```bash
   make
   ```
3. Run the executable:
   ```bash
   ./bin/engine.exe
   ```

---
*Built by Pawan*
