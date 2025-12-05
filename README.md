# Cub3D

Cub3D is a simple 3D game engine inspired by **Wolfenstein 3D**, built entirely in **C** using the **MLX42** graphics library.
The goal of the project is to implement **raycasting** from scratch, build a minimal rendering pipeline, handle movement, and create a simple first-person environment.

This project was created as part of the Codam (42 Network) curriculum and completed as a **team project**.

---

## 🚀 Features

- Raycasting renderer (DDA algorithm)
- Wall rendering with textured surfaces
- Player movement and rotation
- Map parsing from `.cub` files
- Collision detection
- Window management using MLX42
- Minimap (dynamic, follows player)
- Doors (open/close interaction)
- Animated sprites

---

## 🎮 Demo

![Gameplay preview](docs/media/demo.gif)

---

## 👥 Team

Project built by a team of two students at Codam (42 Network): **Merel** and **me**

### What we built together
- Core raycasting implementation  
- Player movement and rotation  
- Basic rendering pipeline  

### My contribution
- Wall textures
- Map validation
- Door mechanics

---

## ⌨️ Controls
| Action           | Key / Input    |
| ---------------- | -------------- |
| Move forward     | W              |
| Move backward    | S              |
| Strafe left      | A              |
| Strafe right     | D              |
| Rotate left      | ←              |
| Rotate right     | →              |
| Open/close door  | Space          |
| Show/hide minimap| M              |
| Mouse look       | Mouse movement |
| Exit             | ESC            |

---

## 🗺️ Map Format (.cub)

A valid map includes:
- 4 wall textures: NO, SO, WE, EA
- F and C for floor/ceiling colors
- A closed map layout
- Allowed characters:
    - 1 — wall
    - 0 — empty
    - N/S/E/W — player start position and direction
    - D — door
    - G/F — sprites (ghost/fire)

Example:
```
NO ./textures/wall_north.png
SO ./textures/wall_south.png
WE ./textures/wall_west.png
EA ./textures/wall_east.png
F 220,100,0
C 225,30,0

1111111
1G00101
10N0D01
1F00101
1111111
```

---

## 📜 About MLX42

This project uses MLX42, a modern OpenGL-based graphics library.
Per subject requirements, the full MLX42 library is included directly in this repository, not linked externally.

MLX42 official repository:

https://github.com/codam-coding-college/MLX42

---

## 🔧 Build and Run

**1.** Install all dependencies for MLX42 for you OS:
- [**Linux**](https://github.com/codam-coding-college/MLX42?tab=readme-ov-file#for-linux)
- [**macOS**](https://github.com/codam-coding-college/MLX42?tab=readme-ov-file#for-linux)
- [**Windows via WSL2**](https://github.com/codam-coding-college/MLX42?tab=readme-ov-file#for-linux)

**2.** Clone this repository.

**3.** Compile:

```make bonus```

**4.** Run with your map

```./cub3d_bonus maps/map1.cub```

### 🔁 Rebuild

```
make fclean
make bonus
```