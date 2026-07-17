#include "rtweekend.h"

#include "camera.h"
#include "color.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"

// ── Render Settings ──────────────────────────────────────────────────────────

const double ASPECT_RATIO      = 16.0 / 9.0;
const int    IMAGE_WIDTH       = 400;   // Book's final render uses 1200
const int    SAMPLES_PER_PIXEL = 100;   // Book's final render uses 500
const int    MAX_DEPTH         = 50;    // Maximum ray bounces

// ── Scene ────────────────────────────────────────────────────────────────────

// The final scene of the book: a big ground sphere, three feature spheres
// (glass, matte, metal) and a grid of small random spheres around them.
hittable_list random_scene()
{
    hittable_list world;

    // The ground is just one huge matte sphere.
    auto ground_material = make_shared<lambertian>(color(0.5, 0.5, 0.5));
    world.add(make_shared<sphere>(point3(0, -1000, 0), 1000, ground_material));

    // Grid of small random spheres.
    for (int a = -11; a < 11; a++)
    {
        for (int b = -11; b < 11; b++)
        {
            auto choose_mat = random_double();
            point3 center(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());

            // Skip spheres too close to the big center one.
            if ((center - point3(4, 0.2, 0)).length() > 0.9)
            {
                shared_ptr<material> sphere_material;

                if (choose_mat < 0.8)
                {
                    // Diffuse (80% chance)
                    auto albedo = color::random() * color::random();
                    sphere_material = make_shared<lambertian>(albedo);
                }
                else if (choose_mat < 0.95)
                {
                    // Metal (15% chance)
                    auto albedo = color::random(0.5, 1);
                    auto fuzz = random_double(0, 0.5);
                    sphere_material = make_shared<metal>(albedo, fuzz);
                }
                else
                {
                    // Glass (5% chance)
                    sphere_material = make_shared<dielectric>(1.5);
                }

                world.add(make_shared<sphere>(center, 0.2, sphere_material));
            }
        }
    }

    // The three big feature spheres.
    auto material1 = make_shared<dielectric>(1.5);
    world.add(make_shared<sphere>(point3(0, 1, 0), 1.0, material1));

    auto material2 = make_shared<lambertian>(color(0.4, 0.2, 0.1));
    world.add(make_shared<sphere>(point3(-4, 1, 0), 1.0, material2));

    auto material3 = make_shared<metal>(color(0.7, 0.6, 0.5), 0.0);
    world.add(make_shared<sphere>(point3(4, 1, 0), 1.0, material3));

    return world;
}

// ── Entry point ──────────────────────────────────────────────────────────────

int main()
{
    std::clog << "Ray Tracing in One Weekend" << std::endl;
    std::clog << "==========================" << std::endl;
    std::clog << "Image size: " << IMAGE_WIDTH << " x "
              << int(IMAGE_WIDTH / ASPECT_RATIO) << std::endl;
    std::clog << "Samples per pixel: " << SAMPLES_PER_PIXEL << std::endl;
    std::clog << "Max bounce depth: " << MAX_DEPTH << std::endl;
    std::clog << std::endl;

    // 1. Build the scene.
    hittable_list world = random_scene();
    std::clog << "Scene built (" << world.objects.size() << " objects)." << std::endl;

    // 2. Configure the camera.
    camera cam;

    cam.aspect_ratio      = ASPECT_RATIO;
    cam.image_width       = IMAGE_WIDTH;
    cam.samples_per_pixel = SAMPLES_PER_PIXEL;
    cam.max_depth         = MAX_DEPTH;

    cam.vfov     = 20;
    cam.lookfrom = point3(13, 2, 3);
    cam.lookat   = point3(0, 0, 0);
    cam.vup      = vec3(0, 1, 0);

    cam.defocus_angle = 0.6;
    cam.focus_dist    = 10.0;

    // 3. Render! The image goes to stdout, progress goes to stderr.
    cam.render(world);
}
