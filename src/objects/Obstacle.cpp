#include "objects/Obstacle.h"

#include <algorithm>

#include "core/ModelResource.h"
#include "raymath.h"
#include "rlgl.h"

void Obstacle::SetModel(const ModelResource* model)
{
    m_model = model;
    if (m_model == nullptr) return;

    const BoundingBox box = m_model->Bounds();
    const Vector3 centre = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);
    const Vector3 size = Vector3Subtract(box.max, box.min);
    const float longest = std::max({size.x, size.y, size.z});
    const float scale = (longest > 0.0f) ? (m_radius * 2.3f) / longest : 1.0f;

    m_fit = MatrixMultiply(MatrixTranslate(-centre.x, -centre.y, -centre.z),
                           MatrixScale(scale, scale, scale));
}

void Obstacle::Spawn(Vector3 position, float ownSpeed, Vector3 spinAxis, float spinDegreesPerSecond)
{
    m_position = position;
    m_previous = position;
    m_ownSpeed = ownSpeed;
    m_spinAxis = Vector3Normalize(spinAxis);
    m_spinSpeed = spinDegreesPerSecond;
    m_angle = 0.0f;
    m_passed = false;
    m_active = true;
}

void Obstacle::Update(float deltaSeconds)
{
    m_previous = m_position;
    m_position.z += (m_worldSpeed + m_ownSpeed) * deltaSeconds;
    m_angle += m_spinSpeed * deltaSeconds;
    if (m_position.z > 25.0f) m_active = false;  // behind the camera
}

bool Obstacle::ConsumePassed(float shuttleZ)
{
    if (m_passed || m_position.z <= shuttleZ) return false;
    m_passed = true;
    return true;
}

Matrix Obstacle::WorldMatrix() const
{
    const Matrix spin = MatrixRotate(m_spinAxis, m_angle * DEG2RAD);
    return MatrixMultiply(spin, MatrixTranslate(m_position.x, m_position.y, m_position.z));
}

void Obstacle::Draw() const
{
    const Matrix world = WorldMatrix();

    if (m_model != nullptr)
    {
        Model view = m_model->Get();  // cheap copy; see Shuttle::DrawModel
        view.transform = MatrixMultiply(m_fit, world);
        DrawModel(view, {0.0f, 0.0f, 0.0f}, 1.0f, Tint());
    }
    else
    {
        rlPushMatrix();
        rlMultMatrixf(MatrixToFloat(world));
        DrawShape();
        rlPopMatrix();
    }
}
