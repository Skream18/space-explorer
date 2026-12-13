#include "world/PlanetMeshFactory.h"

#include <cmath>
#include <initializer_list>

namespace
{
struct Vertex
{
    Vector3 position;
    Vector3 normal;
    Vector2 uv;
};

// Collects triangles and hands them to raylib.
class MeshBuilder
{
public:
    explicit MeshBuilder(int triangles)
    {
        m_mesh.triangleCount = triangles;
        m_mesh.vertexCount = triangles * 3;
        const auto n = static_cast<unsigned int>(m_mesh.vertexCount);
        m_mesh.vertices = static_cast<float*>(MemAlloc(n * 3 * sizeof(float)));
        m_mesh.normals = static_cast<float*>(MemAlloc(n * 3 * sizeof(float)));
        m_mesh.texcoords = static_cast<float*>(MemAlloc(n * 2 * sizeof(float)));
    }

    void Triangle(const Vertex& a, const Vertex& b, const Vertex& c)
    {
        for (const Vertex* v : {&a, &b, &c})
        {
            float* p = m_mesh.vertices + m_count * 3;
            float* nrm = m_mesh.normals + m_count * 3;
            float* t = m_mesh.texcoords + m_count * 2;
            p[0] = v->position.x; p[1] = v->position.y; p[2] = v->position.z;
            nrm[0] = v->normal.x; nrm[1] = v->normal.y; nrm[2] = v->normal.z;
            t[0] = v->uv.x; t[1] = v->uv.y;
            ++m_count;
        }
    }

    Mesh Upload()
    {
        UploadMesh(&m_mesh, false);
        return m_mesh;
    }

private:
    Mesh m_mesh{};
    int m_count = 0;
};
}  // namespace

Mesh PlanetMeshFactory::Sphere(int rings, int slices)
{
    MeshBuilder builder(rings * slices * 2);
    const auto at = [&](int ring, int slice) {
        const float v = static_cast<float>(ring) / static_cast<float>(rings);
        const float u = static_cast<float>(slice) / static_cast<float>(slices);
        const Vector3 p = {std::sin(PI * v) * std::cos(2 * PI * u), std::cos(PI * v),
                           std::sin(PI * v) * std::sin(2 * PI * u)};
        return Vertex{p, p, {1.0f - u, v}};  // on a unit sphere, normal = position
    };
    for (int r = 0; r < rings; ++r)
    {
        for (int s = 0; s < slices; ++s)
        {
            builder.Triangle(at(r, s), at(r + 1, s + 1), at(r + 1, s));
            builder.Triangle(at(r, s), at(r, s + 1), at(r + 1, s + 1));
        }
    }
    return builder.Upload();
}

Mesh PlanetMeshFactory::Ring(float innerRadius, float outerRadius, int slices)
{
    MeshBuilder builder(slices * 2);
    const auto at = [&](float radius, float u, int slice) {
        const float angle = 2 * PI * static_cast<float>(slice) / static_cast<float>(slices);
        return Vertex{{radius * std::cos(angle), 0.0f, radius * std::sin(angle)}, {0.0f, 1.0f, 0.0f}, {u, 0.5f}};
    };
    for (int s = 0; s < slices; ++s)
    {
        const Vertex a = at(innerRadius, 0.0f, s);
        const Vertex b = at(outerRadius, 1.0f, s);
        const Vertex c = at(outerRadius, 1.0f, s + 1);
        const Vertex d = at(innerRadius, 0.0f, s + 1);
        builder.Triangle(a, c, b);
        builder.Triangle(a, d, c);
    }
    return builder.Upload();
}
