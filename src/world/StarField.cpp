#include "world/StarField.h"

#include <cmath>

#include "raymath.h"
#include "rlgl.h"
#include "util/MathUtils.h"
#include "util/Random.h"

StarField::StarField(int starCount)
{
    Random random;
    m_stars.reserve(static_cast<size_t>(starCount));

    for (int i = 0; i < starCount; ++i)
    {
        // A random direction, spread evenly over a sphere. (Picking a random
        // height and a random angle around gives an even spread.)
        const float height = random.Range(-1.0f, 1.0f);
        const float angle  = random.Range(0.0f, 2.0f * MathUtils::kPi);
        const float ring   = std::sqrt(1.0f - height * height);

        Star star{};
        star.direction = {ring * std::cos(angle), height, ring * std::sin(angle)};

        // Most stars are faint and small; a few are bright and bigger.
        const float brightness = std::pow(random.Range(0.0f, 1.0f), 3.0f);
        star.size = 0.9f + brightness * 2.6f;

        // Slight colour tint: blue-white, white or warm yellow-white.
        const float tint = random.Range(-1.0f, 1.0f);
        const auto channel = [](float value) {
            return static_cast<unsigned char>(Clamp(value, 0.0f, 255.0f));
        };
        const float level = 110.0f + brightness * 145.0f;
        star.color = {channel(level + tint * -12.0f), channel(level), channel(level + tint * 18.0f), 255};

        m_stars.push_back(star);
    }
}

void StarField::Draw(const Camera3D& camera, float brightness) const
{
    // To make each star a small square that always faces us (a "billboard"),
    // we need the camera's right and up directions.
    const Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    const Vector3 right   = Vector3Normalize(Vector3CrossProduct(forward, camera.up));
    const Vector3 up      = Vector3CrossProduct(right, forward);

    // A star's size on screen should not depend on how far away the sphere is,
    // so we scale by the distance. 0.0011 ~ one pixel at 60 degrees FOV, 720p.
    const float pixel = kDistance * 0.0011f;

    // raylib collects drawing into batches; finish earlier drawing first so the
    // depth setting below applies to the stars only.
    rlDrawRenderBatchActive();
    rlDisableDepthMask();  // stars never block anything drawn after them
    rlBegin(RL_QUADS);
    for (const Star& star : m_stars)
    {
        const Vector3 centre = Vector3Add(camera.position, Vector3Scale(star.direction, kDistance));
        const Vector3 r = Vector3Scale(right, star.size * pixel * 0.5f);
        const Vector3 u = Vector3Scale(up, star.size * pixel * 0.5f);

        rlColor4ub(star.color.r, star.color.g, star.color.b,
                   static_cast<unsigned char>(static_cast<float>(star.color.a) * brightness));
        // Four corners, counter-clockwise as seen from the camera.
        rlVertex3f(centre.x - r.x + u.x, centre.y - r.y + u.y, centre.z - r.z + u.z);
        rlVertex3f(centre.x - r.x - u.x, centre.y - r.y - u.y, centre.z - r.z - u.z);
        rlVertex3f(centre.x + r.x - u.x, centre.y + r.y - u.y, centre.z + r.z - u.z);
        rlVertex3f(centre.x + r.x + u.x, centre.y + r.y + u.y, centre.z + r.z + u.z);
    }
    rlEnd();
    rlDrawRenderBatchActive();  // draw the stars now, while depth writing is off
    rlEnableDepthMask();
}
