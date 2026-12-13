#include "world/PlanetTextureFactory.h"

#include <algorithm>
#include <cmath>

#include "raymath.h"
#include "util/Random.h"

namespace
{
constexpr int kWidth = 512;
constexpr int kHeight = 256;

// A repeatable "random" number from 0 to 1 for each whole-number point.
float Hash(int x, int y, int z)
{
    unsigned int h = static_cast<unsigned int>(x) * 374761393u + static_cast<unsigned int>(y) * 668265263u +
                     static_cast<unsigned int>(z) * 2147483647u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return static_cast<float>(h & 0xffffu) / 65535.0f;
}

// Smoothly blends between the random values at the corners of a cube.
float Noise(Vector3 p)
{
    const int x = static_cast<int>(std::floor(p.x));
    const int y = static_cast<int>(std::floor(p.y));
    const int z = static_cast<int>(std::floor(p.z));
    const auto ease = [](float t) { return t * t * (3.0f - 2.0f * t); };
    const float fx = ease(p.x - std::floor(p.x));
    const float fy = ease(p.y - std::floor(p.y));
    const float fz = ease(p.z - std::floor(p.z));
    const auto row = [&](int dy, int dz) { return Lerp(Hash(x, y + dy, z + dz), Hash(x + 1, y + dy, z + dz), fx); };
    return Lerp(Lerp(row(0, 0), row(1, 0), fy), Lerp(row(0, 1), row(1, 1), fy), fz);
}

// Several layers of noise: big shapes plus finer and finer detail.
float Fractal(Vector3 p)
{
    float total = 0.0f;
    float weight = 0.5f;
    for (int i = 0; i < 5; ++i)
    {
        total += weight * Noise(p);
        p = Vector3Scale(p, 2.1f);
        weight *= 0.5f;
    }
    return total;
}

Color Mix(Color a, Color b, float t)
{
    t = Clamp(t, 0.0f, 1.0f);
    const auto mix = [t](unsigned char from, unsigned char to) {
        return static_cast<unsigned char>(Lerp(static_cast<float>(from), static_cast<float>(to), t));
    };
    return {mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b), mix(a.a, b.a)};
}

// Fills an image by asking 'paint' for the colour at each point of a sphere.
// Sampling noise ON the sphere means there is no visible seam.
template <typename Paint>
Image PaintSphere(Paint paint)
{
    Image image = GenImageColor(kWidth, kHeight, BLANK);
    for (int y = 0; y < kHeight; ++y)
    {
        const float latitude = PI * (static_cast<float>(y) + 0.5f) / kHeight;
        for (int x = 0; x < kWidth; ++x)
        {
            const float longitude = 2.0f * PI * static_cast<float>(x) / kWidth;
            const Vector3 p = {std::sin(latitude) * std::cos(longitude), std::cos(latitude),
                               std::sin(latitude) * std::sin(longitude)};
            ImageDrawPixel(&image, x, y, paint(p));
        }
    }
    return image;
}

Color EarthColor(Vector3 p)
{
    const float land = Fractal(Vector3Scale(p, 2.2f));
    const float detail = Fractal(Vector3Scale(p, 7.0f));
    Color color;
    if (land > 0.51f)
    {
        color = Mix({52, 98, 48, 255}, {160, 135, 90, 255}, (detail - 0.4f) * 4.0f);
    }
    else
    {
        color = Mix({8, 30, 80, 255}, {28, 80, 140, 255}, (land - 0.36f) * 6.0f);
    }
    const float ice = (std::fabs(p.y) + detail * 0.2f - 0.93f) * 14.0f;
    return Mix(color, {235, 240, 245, 255}, ice);
}

Color MarsColor(Vector3 p)
{
    const float broad = Fractal(Vector3Scale(p, 2.0f));
    Color color = Mix({110, 50, 30, 255}, {205, 118, 66, 255}, (broad - 0.3f) * 2.6f);
    color = Mix(color, {80, 45, 38, 255}, (Fractal(Vector3Scale(p, 6.0f)) - 0.5f) * 3.0f);
    return Mix(color, {230, 225, 220, 255}, (std::fabs(p.y) - 0.93f) * 25.0f);
}

// Gas giants: stripes by latitude, wobbled by noise.
Color Bands(Vector3 p, Color dark, Color light, float count)
{
    const float wobble = Fractal(Vector3Scale(p, 4.0f)) - 0.5f;
    const float wave = std::sin((p.y + wobble * 0.18f) * count) * 0.5f + 0.5f;
    return Mix(dark, light, wave * 0.8f + Fractal(Vector3Scale(p, 9.0f)) * 0.3f);
}
}  // namespace

Image PlanetTextureFactory::Surface(PlanetKind kind)
{
    switch (kind)
    {
    case PlanetKind::Earth:
        return PaintSphere(EarthColor);
    case PlanetKind::Mars:
        return PaintSphere(MarsColor);
    case PlanetKind::Jupiter:
        return PaintSphere([](Vector3 p) {
            Color color = Bands(p, {150, 105, 75, 255}, {230, 215, 190, 255}, 22.0f);
            const float spot = Vector3Distance(p, Vector3Normalize({0.3f, -0.35f, 1.0f}));
            return Mix({170, 70, 45, 255}, color, (spot - 0.13f) * 14.0f);
        });
    case PlanetKind::Saturn:
        return PaintSphere([](Vector3 p) { return Bands(p, {180, 150, 105, 255}, {232, 212, 165, 255}, 16.0f); });
    case PlanetKind::Moon:
    default:
    {
        Image image = PaintSphere([](Vector3 p) {
            return Mix({70, 70, 72, 255}, {175, 172, 168, 255}, (Fractal(Vector3Scale(p, 3.0f)) - 0.25f) * 2.0f);
        });
        Random random(11);
        for (int i = 0; i < 90; ++i)  // craters: a dark floor with a bright rim
        {
            const int x = random.Range(0, kWidth - 1);
            const int y = random.Range(30, kHeight - 30);
            const int r = random.Range(2, 10);
            ImageDrawCircle(&image, x, y, r, {165, 162, 158, 255});
            ImageDrawCircle(&image, x + 1, y + 1, r - 1, {100, 100, 102, 255});
        }
        return image;
    }
    }
}

Image PlanetTextureFactory::EarthClouds()
{
    return PaintSphere([](Vector3 p) {
        const float n = Fractal({p.x * 3.0f + 9.0f, p.y * 7.0f, p.z * 3.0f});
        const auto alpha = static_cast<unsigned char>(Clamp((n - 0.47f) * 5.0f, 0.0f, 1.0f) * 255.0f);
        return Color{255, 255, 255, alpha};
    });
}

Image PlanetTextureFactory::SunSurface()
{
    return PaintSphere([](Vector3 p) {
        return Mix({255, 190, 80, 255}, {255, 250, 225, 255}, (Fractal(Vector3Scale(p, 8.0f)) - 0.3f) * 2.5f);
    });
}

Image PlanetTextureFactory::SaturnRing()
{
    Image image = GenImageColor(256, 4, BLANK);
    for (int x = 0; x < 256; ++x)
    {
        const float n = Noise({static_cast<float>(x) * 0.12f, 0.5f, 0.5f});
        const bool gap = x > 160 && x < 176;  // the dark "Cassini division"
        const auto alpha = static_cast<unsigned char>(gap ? 25.0f : 70.0f + n * 180.0f);
        ImageDrawLine(&image, x, 0, x, 3, {214, 196, 160, alpha});
    }
    return image;
}
