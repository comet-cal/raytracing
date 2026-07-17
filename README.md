# raytracing

A software ray tracer in C++, following Peter Shirley's
[_Ray Tracing in One Weekend_](https://raytracing.github.io/books/RayTracingInOneWeekend.html).
Covers the full book: spheres, lambertian / metal / dielectric materials,
antialiasing, gamma correction, a positionable camera, and defocus blur.

![Final render](image.png)

## Building

Requires a C++17 compiler (built with MSYS2 UCRT64 g++ on Windows).

```sh
g++ -O3 -std=c++17 main.cc -o raytracer.exe
```

## Rendering

The program writes the image (PPM format) to stdout and progress to stderr:

```sh
./raytracer.exe > image.ppm
```

> **Windows note:** in PowerShell 5.1 use `cmd /c ".\raytracer.exe > image.ppm"` —
> PowerShell's own `>` redirect writes UTF-16 and corrupts the PPM file.

To view the result, convert with ImageMagick (or open the .ppm directly in GIMP/IrfanView):

```sh
magick image.ppm image.png
```

## Settings

Render quality is configured at the top of `main.cc`:

| Constant            | Preview (default) | Book's final render |
| ------------------- | ----------------- | ------------------- |
| `IMAGE_WIDTH`       | 400               | 1200                |
| `SAMPLES_PER_PIXEL` | 100               | 500                 |
| `MAX_DEPTH`         | 50                | 50                  |

The preview settings render in about a minute; the full-quality settings take
roughly an hour single-threaded.

## Project layout

| File              | Purpose                                                        |
| ----------------- | -------------------------------------------------------------- |
| `main.cc`         | Scene setup (the book's final random-spheres scene)            |
| `camera.h`        | Camera, render loop, antialiasing, ray bouncing, defocus blur  |
| `material.h`      | Lambertian, metal (with fuzz), dielectric (glass)              |
| `sphere.h`        | Ray-sphere intersection                                        |
| `hittable.h`      | Hit records and the abstract hittable interface                |
| `hittable_list.h` | Scene container (closest-hit search)                           |
| `vec3.h`          | Vector math and random sampling helpers                        |
| `color.h`         | Pixel output with gamma correction                             |
| `interval.h`      | Min/max range helper                                           |
| `ray.h`           | The ray itself                                                 |
| `rtweekend.h`     | Shared constants, utilities and common includes                |

## Credits

Based on [_Ray Tracing in One Weekend_](https://raytracing.github.io/) by
Peter Shirley, Trevor David Black and Steve Hollasch. The book's reference
code is released under CC0; this implementation follows the book's structure,
restyled and written with AI assistance.
