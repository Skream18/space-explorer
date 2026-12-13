#include "world/RockMeshFactory.h"

#include <cmath>

#include "raymath.h"
#include "util/Random.h"

namespace
{
constexpr int kRings = 12;
constexpr int kSlices = 16;
}

Mesh RockMeshFactory::Build(unsigned int seed)
{
    // A few random waves. Adding them up gives smooth, repeatable "noise":
    // neighbouring triangles get the same push, so no cracks appear.
    Random random(seed);
    Vector3 wave[5];
    float phase[5];
    for (int i = 0; i < 5; ++i)
    {
        wave[i] = {random.Range(-4.0f, 4.0f), random.Range(-4.0f, 4.0f), random.Range(-4.0f, 4.0f)};
        phase[i] = random.Range(0.0f, 6.28f);
    }

    const auto point = [&](int ring, int slice) {
        const float latitude = PI * static_cast<float>(ring) / kRings;
        const float longitude = 2.0f * PI * static_cast<float>(slice % kSlices) / kSlices;
        const Vector3 p = {std::sin(latitude) * std::cos(longitude), std::cos(latitude),
                           std::sin(latitude) * std::sin(longitude)};
        float radius = 1.0f;
        for (int i = 0; i < 5; ++i) radius += 0.09f * std::sin(Vector3DotProduct(p, wave[i]) + phase[i]);
        return Vector3Scale(p, radius);
    };

    Mesh mesh{};
    mesh.triangleCount = kRings * kSlices * 2;
    mesh.vertexCount = mesh.triangleCount * 3;
    const auto count = static_cast<unsigned int>(mesh.vertexCount);
    // MemAlloc is raylib's allocator; UnloadModel() frees this memory later.
    mesh.vertices = static_cast<float*>(MemAlloc(count * 3 * sizeof(float)));
    mesh.normals = static_cast<float*>(MemAlloc(count * 3 * sizeof(float)));
    mesh.texcoords = static_cast<float*>(MemAlloc(count * 2 * sizeof(float)));  // zeroed

    int next = 0;
    const auto triangle = [&](Vector3 a, Vector3 b, Vector3 c) {
        // One normal per triangle gives a sharp, faceted rock look.
        const Vector3 normal = Vector3Normalize(
            Vector3CrossProduct(Vector3Subtract(b, a), Vector3Subtract(c, a)));
        for (const Vector3& v : {a, b, c})
        {
            mesh.vertices[next] = v.x;  mesh.normals[next++] = normal.x;
            mesh.vertices[next] = v.y;  mesh.normals[next++] = normal.y;
            mesh.vertices[next] = v.z;  mesh.normals[next++] = normal.z;
        }
    };

    for (int ring = 0; ring < kRings; ++ring)
    {
        for (int slice = 0; slice < kSlices; ++slice)
        {
            const Vector3 a = point(ring, slice);
            const Vector3 b = point(ring + 1, slice);
            const Vector3 c = point(ring + 1, slice + 1);
            const Vector3 d = point(ring, slice + 1);
            triangle(a, c, b);  // counter-clockwise seen from outside
            triangle(a, d, c);
        }
    }

    UploadMesh(&mesh, false);
    return mesh;
}
