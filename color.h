#ifndef COLOR_H
#define COLOR_H

#include "interval.h"
#include "vec3.h"

// color is just an alias for vec3 with components meaning (r, g, b) in [0,1].
using color = vec3;

// Transform from linear space to gamma space (gamma 2, so just a square root).
inline double linear_to_gamma(double linear_component)
{
    if (linear_component > 0)
        return std::sqrt(linear_component);

    return 0;
}

// Writes a single pixel to the output stream as "R G B" bytes (0-255).
void write_color(std::ostream& out, const color& pixel_color)
{
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    // 1. Apply gamma correction so the image doesn't look too dark.
    r = linear_to_gamma(r);
    g = linear_to_gamma(g);
    b = linear_to_gamma(b);

    // 2. Translate the [0,1] component values to the byte range [0,255].
    static const interval intensity(0.000, 0.999);
    int rbyte = int(256 * intensity.clamp(r));
    int gbyte = int(256 * intensity.clamp(g));
    int bbyte = int(256 * intensity.clamp(b));

    // 3. Write out the pixel color components.
    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif
