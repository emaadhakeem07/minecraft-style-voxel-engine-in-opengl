# Minecraft Voxel Engine

A Minecraft-style voxel engine written from scratch in C++ with OpenGL, GLFW
and GLSL. It generates a seeded procedural world in chunks, renders it with
face culling and transparency, and uses the stencil buffer to drive
per-object shader effects.

## Features

### World
- Chunk-based world (16 x 32 x 16 blocks per chunk), generated on demand
  around the player in  eight neighboring directions
- Seed-based procedural terrain: heights are sampled on a coarse grid and
  smoothly interpolated between sample points
- Chunk borders are matched against already-generated neighbors, so terrain
  joins seamlessly
- Block types: grass, wood, leaves, glass, water, stone, bedrock
- Trees placed with a spacing rule so they cluster naturally without overlapping
- Water filling low terrain, with per-block water height (0-4)

### Rendering
- Face culling: only block faces touching air, glass or water are drawn
- Two-pass rendering: opaque blocks first, then glass and water
- Stencil buffer tagging (terrain, entities, water) so shaders can treat
  each differently
- Projected shadows for entities
- Procedural low-poly fish mesh, drawn in multiple shader stages
- Custom GLSL shaders for terrain, entities, shadows and UI
- Texture loading with stb_image
- In-game UI overlay

## Built With

C++ / C, OpenGL, GLFW, GLAD, stb_image

## Project Structure

    src/        Source code, headers and GLSL shaders
    include/    GLFW, GLAD and KHR headers
    lib/        GLFW libraries
    bin/        Compiled output

## How to compile

