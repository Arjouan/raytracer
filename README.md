# Raytracer

A C++ raytracer project (EPITECH B-OOP-400)
Authors : Sakhr Lameiti, Ouassim Abdi, Robin Estebe, Arnaud Jouan

<p align="center">
  <img src="docs/images/spheres.webp" alt="Seven coloured spheres on a grey plane, with shadows, rendered by this raytracer" width="500">
</p>

---

## Features

- **Configurable scenes** via `.cfg` files (libconfig format)
- Supports **spheres**, **planes**, **cylinders** and **cones** as primitives
- **Flat color** materials
- **Directional** and **ambient** lights
- Fixed **camera** at the origin
- Outputs images in **PPM** format

---

## Build Instructions

1. **Install dependencies:**
   - CMake 3.10 or newer and `pkg-config`
   - `libconfig++` (for scene parsing)
   - C++17 compiler (e.g. `g++`)

   On Debian or Ubuntu:
   ```sh
   sudo apt install cmake make g++ pkg-config libconfig++-dev
   ```

2. **Build the project:**
   ```sh
   mkdir -p build
   cd build
   cmake .. -DCMAKE_BUILD_TYPE=Release
   make
   ```

---

## Usage

From the `build` folder, give the program a scene file:

```sh
./raytracer scenes/sphere_plan.cfg
```

The build copies every scene from `src/scenes/` into `build/scenes/`.

The output image will be written as `output.ppm` in the current directory.

---

## Scene File Example

This is [`src/scenes/sphere_plan.cfg`](src/scenes/sphere_plan.cfg):

```cfg
camera = (
    {
        name = "Main";
        size = { width = 500; height = 500; };
        position = { x = 0.0; y = 0.0; z = 0.0; };
        lookAt = { x = 0.0; y = 0.0; z = -1.0; };
        fieldOfView = 60.0;
    }
)

materials = (
    {
        name = "red";
        objectColor = { r = 255; g = 0; b = 0; };
    },
    {
        name = "gray";
        objectColor = { r = 128; g = 128; b = 128; };
    }
)

objects = (
    {
        name = "Ball";
        type = "sphere";
        material = "red";
        origin = { x = 0.0; y = 0.0; z = -10.0; };
        properties = { radius = 3.0; };
    },
    {
        name = "Ground";
        type = "plane";
        material = "gray";
        origin = { x = 0.0; y = -3.0; z = 0.0; };
        properties = {
            normal = { x = 0.0; y = 1.0; z = 0.0; };
        };
    }
)

lights = {
    ambient = 0.3;
    directional = (
        { x = -1.0; y = -1.0; z = -1.0; }
    );
}
```

For now, the camera is fixed: it sits at the origin, faces negative z, has a 60° field of view and renders 500 × 500 images. The scene file still needs a `camera` block with a `size`, but its values don't change the image yet.

---

## Output

- The rendered image is saved as `output.ppm`.
- You can view it with any image viewer that supports PPM, or convert it to PNG/JPG using [ImageMagick](https://imagemagick.org/):

  ```sh
  convert output.ppm output.png
  ```
or by doing :
```
 xdg-open output.ppm
```
in the terminal

---

## Project Structure

- `src/` - Source code
- `src/scenes/` - Example scene files
- `src/core/` - Core raytracer classes
- `src/primitives/` - Geometric primitives
- `src/materials/` - Material classes
- `src/lights/` - Light sources
- `src/parser/` - Scene file parser

---

## License

This project is for educational purposes (EPITECH).
