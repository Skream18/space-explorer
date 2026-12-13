#include "fx/ParticleSystem.h"

#include "raymath.h"
#include "rlgl.h"

ParticleSystem::ParticleSystem(const Texture2D& dot, std::size_t capacity)
    : m_dot(dot)
    , m_particles(capacity)  // all memory is reserved here, once
{
}

void ParticleSystem::Emit(Vector3 position, Vector3 velocity, const ParticleStyle& style)
{
    Particle& p = m_particles[m_next];
    m_next = (m_next + 1) % m_particles.size();

    p.position = position;
    p.velocity = Vector3Add(velocity, {m_random.Range(-style.spread, style.spread),
                                       m_random.Range(-style.spread, style.spread),
                                       m_random.Range(-style.spread, style.spread)});
    p.style = style;
    p.age = 0.0f;
    p.life = m_random.Range(style.minLife, style.maxLife);
}

void ParticleSystem::Update(float deltaSeconds, Vector3 drift)
{
    for (Particle& p : m_particles)
    {
        if (p.life <= 0.0f) continue;
        p.age += deltaSeconds;
        if (p.age >= p.life)
        {
            p.life = 0.0f;
            continue;
        }
        p.position = Vector3Add(p.position, Vector3Scale(Vector3Add(p.velocity, drift), deltaSeconds));
    }
}

void ParticleSystem::Draw() const
{
    Draw(MatrixIdentity());
}

void ParticleSystem::Draw(const Matrix& transform) const
{
    rlDrawRenderBatchActive();
    rlDisableDepthMask();  // see-through things must not hide each other
    DrawPass(transform, false);  // smoke first...
    BeginBlendMode(BLEND_ADDITIVE);
    DrawPass(transform, true);   // ...then fire on top
    EndBlendMode();
    rlDrawRenderBatchActive();
    rlEnableDepthMask();
}

void ParticleSystem::DrawPass(const Matrix& transform, bool glow) const
{
    // The camera's "right" and "up" directions, so each dot can face the camera.
    const Matrix view = rlGetMatrixModelview();
    const Vector3 right = {view.m0, view.m4, view.m8};
    const Vector3 up = {view.m1, view.m5, view.m9};

    rlSetTexture(m_dot.id);
    rlBegin(RL_QUADS);
    for (const Particle& p : m_particles)
    {
        if (p.life <= 0.0f || p.style.glow != glow) continue;

        const float t = p.age / p.life;  // 0 = just born, 1 = dying
        const float half = Lerp(p.style.startSize, p.style.endSize, t) * 0.5f;
        const Color color = ColorLerp(p.style.startColor, p.style.endColor, t);
        const Vector3 c = Vector3Transform(p.position, transform);
        const Vector3 r = Vector3Scale(right, half);
        const Vector3 u = Vector3Scale(up, half);

        rlColor4ub(color.r, color.g, color.b, color.a);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(c.x - r.x + u.x, c.y - r.y + u.y, c.z - r.z + u.z);
        rlTexCoord2f(0.0f, 1.0f); rlVertex3f(c.x - r.x - u.x, c.y - r.y - u.y, c.z - r.z - u.z);
        rlTexCoord2f(1.0f, 1.0f); rlVertex3f(c.x + r.x - u.x, c.y + r.y - u.y, c.z + r.z - u.z);
        rlTexCoord2f(1.0f, 0.0f); rlVertex3f(c.x + r.x + u.x, c.y + r.y + u.y, c.z + r.z + u.z);
    }
    rlEnd();
    rlSetTexture(0);
}
