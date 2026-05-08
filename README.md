# Village Fair (Mela) – OpenGL 2D Scene

A 2D computer graphics project depicting a vibrant rural village fair (Mela) in Bangladesh, built with OpenGL and GLUT. The scene includes a rotating Ferris wheel, a push cart carrying goods, colourful stalls, a river with a boat, mountains, trees, floating balloons, and a daytime sky with a sun.

## Features

- **Rotating Ferris wheel** – realistic rotation using `glRotatef`
- **Translating boat** – moves horizontally on the river
- **Floating balloons** – gentle up‑down motion
- **Three detailed stalls** (toy/food/garland)
- **Push cart with load** – colourful boxes, wooden wheels
- **Sun, mountains, clouds, paddy fields, and river**
- **Basic keyboard control** – `ESC` to exit

## Controls

| Key | Action |
|-----|--------|
| `ESC` | Exit the program |

*(No other keyboard controls – the scene is fully animated automatically.)*

## Technologies Used

- **Language:** C / C++
- **Graphics Library:** OpenGL (GLUT)
- **Primitives used:** `GL_QUADS`, `GL_TRIANGLES`, `GL_TRIANGLE_FAN`, `GL_LINES`, `GL_POINTS`, `GL_LINE_STRIP`
- **Build Tools:** GCC / MinGW, Code::Blocks (or any OpenGL‑compatible IDE)

## How to Build and Run

### Prerequisites

- **Linux / macOS:** Install `freeglut` or `glut` development package.
- **Windows:** Install **freeglut** and set up Code::Blocks/MinGW properly.

### Compilation (Linux / macOS)

```bash
g++ village_fair.cpp -o village_fair -lGL -lGLU -lglut
./village_fair
