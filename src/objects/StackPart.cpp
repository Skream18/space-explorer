#include "objects/StackPart.h"

#include "core/ModelResource.h"
#include "rlgl.h"
#include "util/ModelFit.h"

namespace
{
constexpr float kGravity = 6.0f;  // a gentle pull, so dropped parts sink away
}

StackPart::StackPart(const ModelResource* model, float length, float radius, Vector3 offset)
    : m_model(model)
    , m_offset(offset)
    , m_length(length)
{
    m_radius = radius;
    if (m_model != nullptr) m_fit = ModelFit::NoseForward(*m_model, length);
}

void StackPart::Follow(const Matrix& stack)
{
    m_world = MatrixMultiply(MatrixTranslate(m_offset.x, m_offset.y, m_offset.z), stack);
    m_position = {m_world.m12, m_world.m13, m_world.m14};
}

void StackPart::Detach(Vector3 velocity, Vector3 spinAxis, float spinDegreesPerSecond)
{
    m_attached = false;
    m_velocity = velocity;
    m_spinAxis = Vector3Normalize(spinAxis);
    m_spinSpeed = spinDegreesPerSecond;
}

void StackPart::Update(float deltaSeconds)
{
    if (m_attached) return;

    // Tumble around its own centre: rotate in its own space first...
    m_world = MatrixMultiply(MatrixRotate(m_spinAxis, m_spinSpeed * DEG2RAD * deltaSeconds), m_world);

    // ...then move it (and let gravity bend its path downwards).
    m_velocity.y -= kGravity * deltaSeconds;
    m_world.m12 += m_velocity.x * deltaSeconds;
    m_world.m13 += m_velocity.y * deltaSeconds;
    m_world.m14 += m_velocity.z * deltaSeconds;
    m_position = {m_world.m12, m_world.m13, m_world.m14};
}

void StackPart::Draw() const
{
    if (m_model != nullptr)
    {
        Model view = m_model->Get();  // cheap copy; see Shuttle::DrawModel
        view.transform = MatrixMultiply(m_fit, m_world);
        DrawModel(view, {0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
        return;
    }
    rlPushMatrix();
    rlMultMatrixf(MatrixToFloat(m_world));
    DrawShape();
    rlPopMatrix();
}
