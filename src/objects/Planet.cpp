#include "objects/Planet.h"

#include "raymath.h"
#include "rlgl.h"

namespace
{
constexpr float kAxisTilt = 23.5f;

// Draws a shared model with our own transform (see Shuttle::DrawModel).
void DrawShared(const ModelResource& resource, const Matrix& transform)
{
    Model view = resource.Get();
    view.transform = transform;
    DrawModel(view, {0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
}
}

Planet::Planet(const PlanetLibrary& library, PlanetKind kind, float radius)
    : m_library(library)
    , m_kind(kind)
{
    m_radius = radius;
}

void Planet::Update(float deltaSeconds)
{
    m_spin += 1.5f * deltaSeconds;
    m_cloudSpin += 2.4f * deltaSeconds;  // clouds drift over the surface
}

Matrix Planet::Transform(float scale, float spinDegrees) const
{
    Matrix m = MatrixScale(scale, scale, scale);
    m = MatrixMultiply(m, MatrixRotateY(spinDegrees * DEG2RAD));
    m = MatrixMultiply(m, MatrixRotateZ(kAxisTilt * DEG2RAD));
    m = MatrixMultiply(m, MatrixRotateX(12.0f * DEG2RAD));  // tip towards us a little
    return MatrixMultiply(m, MatrixTranslate(m_position.x, m_position.y, m_position.z));
}

void Planet::Draw() const
{
    const PlanetVisual& visual = m_library.Visual(m_kind);

    m_library.SurfaceShader().Set(m_view, visual.rim, visual.shine);
    DrawShared(*visual.surface, Transform(m_radius, m_spin));

    if (visual.clouds != nullptr && m_showClouds)
    {
        // See-through parts must not write depth, or they would hide the halo.
        rlDrawRenderBatchActive();
        rlDisableDepthMask();
        DrawShared(*visual.clouds, Transform(m_radius * 1.012f, m_cloudSpin));
        rlEnableDepthMask();
    }

    if (visual.halo && m_showHalo && m_library.HaloShader().IsValid())
    {
        m_library.HaloShader().Set(m_view, visual.rim, 0.0f);
        rlDrawRenderBatchActive();  // finish earlier drawing before changing settings
        rlSetCullFace(RL_CULL_FACE_FRONT);
        rlDisableDepthMask();
        DrawShared(m_library.Halo(), Transform(m_radius * 1.07f, 0.0f));
        rlEnableDepthMask();
        rlSetCullFace(RL_CULL_FACE_BACK);
    }

    if (visual.ring != nullptr)
    {
        rlDisableBackfaceCulling();  // a ring is visible from above and below
        rlDisableDepthMask();
        DrawShared(*visual.ring, Transform(m_radius, 0.0f));
        rlEnableDepthMask();
        rlEnableBackfaceCulling();
    }
}
