*This project has been created as part of the 42 curriculum by ethutin-, toespino.*

# miniRT

*My first RayTracer with ~~MiniLibX~~ MacroLibX.*

## Description

**miniRT** is a minimal CPU based ray tracer.

The goal of the project is to understand how a 3D image is built from scratch:
casting a ray through every pixel, finding what it hits, and computing the
colour of that point from the lights of the scene.

### Features

- Geometric objects: **sphere**, **plane** and **cylinder**.
- Lighting: **ambient** light and **diffuse** light from a spot light,
  with **hard shadows**.
- Interactive: the camera can be rotated, the field of view changed
  and the objects resized while the program is running (see [Controls](#controls)).

### Scene file format

A scene is file with the `.rt` extension.
One element per line, written as an identifier followed by its fields,
**separated by spaces** (tabs are rejected).
Elements can be written in any order and separated by blank lines.
The elements written with a capital letter can appear only **once**, and a
valid scene contains `A`, `C`, `L` and at least one object.

| Id   | Element       | Fields                                                                              |
|------|---------------|-------------------------------------------------------------------------------------|
| `A`  | Ambient light | ratio `[0.0, 1.0]`, colour `R,G,B` `[0, 255]`                                       |
| `C`  | Camera        | position `x,y,z`, normalized orientation `x,y,z` `[-1, 1]`, FOV `[0, 180]`          |
| `L`  | Light         | position `x,y,z`, brightness `[0.0, 1.0]`, colour `R,G,B`                          |
| `sp` | Sphere        | centre `x,y,z`, diameter, colour `R,G,B`                                            |
| `pl` | Plane         | a point `x,y,z`, normalized normal `x,y,z` `[-1, 1]`, colour `R,G,B`                |
| `cy` | Cylinder      | centre `x,y,z`, normalized axis `x,y,z` `[-1, 1]`, diameter, height, colour `R,G,B` |

Example:

```
A  0.2                        255,255,255
C  -50,0,20     0,0,1         70
L  -40,0,30     0.7           255,255,255

pl 0,0,0        0,1.0,0       255,0,225
sp 0,0,20       20            255,0,0
cy 50.0,0.0,20.6 0,0,1.0      14.2   21.42   10,0,255
```

### Controls

The window opens at 760 x 480 pixels. Keep the program launched from the root
of the repository (see [Instructions](#instructions)).

| Input                              | Action                                        |
|------------------------------------|-----------------------------------------------|
| `ESC` or the window's red cross    | Quit the program                              |
| `A` / `D`                          | Turn the camera left / right (yaw)            |
| `W` / `S`                          | Turn the camera up / down (pitch)             |
| `Q` / `E`                          | Roll the camera counter-clockwise / clockwise |
| Middle mouse button + drag         | Look around (yaw and pitch)                   |
| Right mouse button + drag          | Roll the camera                               |
| Mouse wheel, numpad `+`, `-`       | Zoom in / out (changes the field of view)     |
| Left mouse button + drag           | Shift the view                                |
| `R` or numpad `0`                  | Reset the view (rotation, shift and zoom)     |
| `F`                                | Toggle full screen                            |
| `Left Ctrl`                        | Toggle the object inspector (see below)       |
| `Left Arrow` / `Right Arrow`       | Move the camera in is x axis                  |
| `Down Arrow` / `Up Arrow`          | Move the camera in is y axis                  |
| `Divide keypad` / `Multi keypad`   | Move the camera in is z axis                  |
| `Left Ctrl`                        | Toggle the object inspector (see below)       |

| Input When left Ctrl toggle        | Action                                        |
|------------------------------------|-----------------------------------------------|
| `A` / `D`                          | Turn the object left / right (yaw)            |
| `W` / `S`                          | Turn the object up / down (pitch)             |
| `Q` / `E`                          | Roll the object counter-clockwise / clockwise |
| Middle mouse button + drag         | Desactivate                                   |
| Right mouse button + drag          | Desactivate                                   |
| Mouse wheel, numpad `+`, `-`       | Use to navigate in object                     |
| Left mouse button + drag           | Desactivate                                   |
| `R` or numpad `0`                  | Desactivate                                   |
| `F`                                | Desactivate                                   |
| `Left Ctrl`                        | Toggle the object inspector                   |
| `Left Arrow` / `Right Arrow`       | Move the object in is x axis                  |
| `Down Arrow` / `Up Arrow`          | Move the object in is y axis                  |
| `Divide keypad` / `Multi keypad`   | Move the object in is z axis                  |
| `4`                                | Seclect Ambient light                         |
| `5`                                | Seclect Lights                                |
| `6`                                | Seclect Camera                                |
| `B`                                | Select Brightness                             |
| `P`                                | Seclect Coordinate                            |


In the **object inspector** (`Left Ctrl`), the mouse wheel cycles through the
objects of the scene. With numpad `1` (sphere radius, cylinder diameter) or
numpad `2` (cylinder height) a property is selected, and the mouse wheel and `+`, `-`
resizes it. 
When `B` toggle and Ambient light or Lights selected, mouse wheel and `+`, `-`
resizes it.
When `P` toggle an Lights selected, Arrow modifie is coordinate.
Press `Left Ctrl` again to leave the inspector.

## Instructions

### Requirements

- Linux, `cc` and `make`.
- SDL2 development files (for example the `libsdl2-dev` package) and a
  Vulkan-capable graphics driver: both are needed by MacroLibX.
- The two dependencies of the project are Git submodules (`libft` and
  `macrolibx`). Clone the repository with its submodules:

```bash
git clone --recursive <repository-url>
# or, in an existing clone:
git submodule update --init --recursive
```

### Compilation

```bash
make          # builds libft, MacroLibX and the miniRT executable
make clean    # removes the object files
make fclean   # removes the object files and the executable
make re       # fclean + all
```

### Execution

```bash
./miniRT *.rt
```

The first and only argument is a scene description file ending with `.rt`.

### Provided scenes

The `scenes/` directory contains scenes to try the program:

- `scenes/object/`: valid scenes showing the objects, the lighting and the
  shadows (`all.rt`, `sphere.rt`, `cylinder.rt`, `inside.rt`,
  `intersection.rt`, `scene.rt`, ...).
- `scenes/camera/`: the same scene seen from several camera positions
  (`view1.rt` to `view8.rt`).
- `scenes/invalid/`: invalid scenes. Each one must be refused with `Error`
  followed by a message, for example:

```bash
./miniRT scenes/invalid/wrong_color_range.rt
```
## Resources

- [Scratchapixel](https://www.scratchapixel.com/): *Introduction to Ray
  Tracing* and the lessons on ray-geometry intersections
- [MacroLibX](https://github.com/seekrs/MacroLibX): the graphics library
- [Nvidia](https://raytracing-docs.nvidia.com/index.html): the nvidia ray-tracing documentation.

In this project AI has been used to understand and testing the rendering process.
