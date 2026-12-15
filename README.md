# Minecraft Attempt

A Minecraft-style voxel engine written from scratch in C++ with OpenGL, GLFW
and GLSL. It generates a seeded procedural world in chunks, renders it with
face culling and transparency, and uses the stencil buffer to help shaders
differentiate between water and land and trees

![A showcase of all the blocks](img/image1.png)

## Features

### World
- Chunk-based world (16 x 32 x 16 blocks per chunk), generated on demand
  around the player in all eight neighboring directions
- Seeded Perlin-noise terrain with several octaves of detail; heights depend
  only on world coordinates, so neighboring chunks always line up
- Block types: grass, wood, leaves, glass, water
- Trees placed with a spacing rule so they cluster naturally without overlapping
- Water filling low terrain
- Place and break blocks and light them on fire

### Rendering
- Face culling: only block faces touching air, glass or water are drawn
- Two-pass rendering: opaque blocks first, then glass and water
- Stencil buffer tagging (terrain, entities, water) so shaders can treat
  each differently
- Procedural low-poly fish mesh, drawn in multiple shader stages
- Custom GLSL shaders for terrain, the outlined fish, leaves and transparent blocks
- Texture loading with stb_image

## Built With

C++ / C, OpenGL, GLFW, GLAD, stb_image

## Project Structure

    src/        Source code, headers and GLSL shaders
    include/    GLFW, GLAD and KHR headers
    lib/        GLFW library (libglfw3dll.a and glfw3.dll)
    bin/        Compiled output (created files are copied here)
    Makefile    Build script

## Requirements

- Windows
- MinGW-w64 (`gcc`, `g++` and `mingw32-make`) on your PATH
- GLFW pre-compiled binaries for MinGW-w64 (`libglfw3dll.a` and `glfw3.dll`
  in `lib/`)
- GLAD files in `include/glad/` and `include/KHR/`

## Building

Open a terminal in the project root (the folder that contains `Makefile`,
`src`, `bin`, `include` and `lib`), then run:

    mingw32-make

The Makefile compiles `src/glad.c` and `src/main.cpp` into `bin/main.exe`,
and copies `glfw3.dll` and the PNG textures into `bin/`. It only rebuilds
what changed, so "Nothing to be done for 'all'" means everything is already
up to date.

| Command                | What it does                               |
|------------------------|--------------------------------------------|
| `mingw32-make`         | Compile the project                        |
| `mingw32-make run`     | Compile (if needed) and run the game       |
| `mingw32-make clean`   | Delete `bin/main.exe` and `bin/glad.o`     |

To force a full rebuild, run `mingw32-make clean` and then `mingw32-make`.

If `mingw32-make` does not work try `make`.

### Building without make

    gcc -c src/glad.c -o bin/glad.o -Iinclude -Isrc
    g++ src/main.cpp bin/glad.o -o bin/main.exe -Iinclude -Isrc -Llib -lglfw3dll -lopengl32 -lgdi32

Copy `glfw3.dll` and the PNG textures into `bin/` yourself.

## Running

    mingw32-make run

The game must be started from inside `bin/`, because it loads shaders from
`../src/` and textures from the current folder. `mingw32-make run` does this
for you. To start it manually:

    cd bin
    main.exe

When it starts, type an integer seed in the console and press Enter. The same
seed always generates the same world.

### Troubleshooting

- **"glfw3.dll was not found"**: copy `glfw3.dll` from `lib/` into `bin/`.
  It must be the MinGW-w64 build, not the Visual Studio one.
- **Black window or missing textures**: make sure you started the game from
  `bin/` and that the four PNG files are in `bin/`.
- **Undefined reference errors for GLFW**: check the filename in `lib/` and
  match it in the `-lglfw3dll` flag.

## Controls

| Key / Mouse   | Action                                             |
|---------------|----------------------------------------------------|
| W A S D       | Move                                               |
| Q / E         | Fly up / down                                      |
| Mouse         | Look around                                        |
| Left click    | Place the selected block (or set a block on fire)  |
| Right click   | Break a block                                      |
| 1 - 6         | Select grass, wood, leaves, fire, glass            |
| K / L         | Decrease / increase field of view                  |
| Enter         | Toggle wireframe mode                              |
| Esc           | Quit                                               |

## Tuning the terrain

The shape of the world is controlled by constants at the top of
`src/terrain.h`:

- `terrain_frequency`: lower gives wider, gentler hills; higher gives busier terrain
- `terrain_octaves`: more octaves add finer detail
- `terrain_base` and `terrain_amplitude`: average ground height and how far it rises and falls
- `water_level`: ground below this height is filled with water

## Screenshots

### A showcase of all the blocks: 
![A showcase of all the blocks](img/image1.png)
### Terrain generation using persin noise
![Terrain generation using perlin noise](img/image2.png)
### Using stencil shaders on the outline of the fish on the ground and trees
![Using stencil shaders on the outline of the fish on the ground and trees](img/image3.png)
### Stencil shaders on the outline of the fish on water
![Stencil shaders on the outline of the fish on water](img/image4.png)