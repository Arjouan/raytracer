# Raytracer

A C++ raytracer project (EPITECH B-OOP-400)
Authors : Sakhr Lameiti, Ouassim Abdi, Robin Estebe, Arnaud Jouan

<p align="center">
  <img src="docs/images/spheres.webp" alt="Seven coloured spheres on a grey plane, with shadows, rendered by this raytracer" width="500">
</p>

---

## Features

- **Configurable scenes** via `.cfg` files (libconfig format)
- Supports **spheres** and **planes** as primitives
- **Flat color** materials
- **Directional** and **ambient** lights
- **Camera** with position, lookAt, FOV, and resolution
- Outputs images in **PPM** format

---

## Build Instructions

1. **Install dependencies:**
   - `libconfig++` (for scene parsing)
   - C++17 compiler (e.g. `g++`)

2. **Build the project:**
   ```sh
   mkdir -p build
   cd build
   cmake .. -DCMAKE_BUILD_TYPE=Release
   make
   ```

---

## Usage

### Run with a scene file

```sh
./raytracer ../src/scenes/test.cfg
```

### Run with the hardcoded scene

```sh
./raytracer
```

The output image will be written as `output.ppm` in the current directory.

---

## Scene File Example

```cfg
camera : {
    position : { x = 0; y = 0; z = 0; };
    lookAt : { x = 0; y = 0; z = -1; };
    fieldOfView = 60;
    resolution : { width = 500; height = 500; };
};

primitives : {
    spheres = (
        {
            x = 0;
            y = 0;
            z = -100;
            r = 30;
            color = { r = 255; g = 0; b = 0; };
        }
    );
    planes = (
        {
            axis = "Y";
            position = -30;
            color = { r = 150; g = 150; b = 150; };
        }
    );
};

lights : {
    ambient = 0.2;
    directional = (
        {
            x = -0.8;
            y = -0.6;
            z = -1;
        }
    );
};
```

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
