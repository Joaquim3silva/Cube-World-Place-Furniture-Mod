# Cube World - Place Furniture Mod

Wanted to place furniture in Cube World? This project explores a hotbar-style furniture placement and customization system for **Cube World (Steam Version)** using `.cub` voxel models from the `sprites` folder.

## Features (Planned / Source Code)
* **Minecraft-Style Hotbar (`1`–`9`):** Quickly select `.cub` furniture models loaded directly from the `sprites` directory.
* **Intuitive Mouse Controls:**
  * **Right-Click:** Place the selected furniture in front of your crosshair.
  * **Left-Click:** Destroy/remove placed furniture at your crosshair.
* **Real-Time Customization:**
  * **`R`:** Rotate furniture by 90 degrees before placing.
  * **`C`:** Cycle through color tints (Original, Dark Wood, Stone, Gold).
  * **`+` / `-`:** Scale furniture size up or down.

## Recommended Ready-to-Use Alternative
If you want to start building and placing custom voxel structures in Cube World (Steam) immediately without compiling C++ from source:
1. Install the **[Cube World Mod Launcher](https://github.com)** in your game's root folder.
2. Download the pre-compiled **[Cube World Building Mod](https://github.com)** `.dll` and place it inside your `Mods` folder.
3. Type `/build` in the in-game chat to place (Right-Click), destroy (Left-Click), and copy voxel colors (Middle-Click) freely.

## Repository Contents
* `main.cpp` — C++ source code structure for reading `.cub` files from `sprites/` and handling hotbar controls via CWSDK.
