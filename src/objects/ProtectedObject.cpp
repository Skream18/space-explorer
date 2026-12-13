#include "objects/ProtectedObject.h"

ProtectedObject::ProtectedObject(float radius, const ModelResource* model)
{
    m_radius = radius;
    m_active = false;
    SetModel(model);
}

HitResult ProtectedObject::OnShot()
{
    m_active = false;
    HitResult result;
    result.scoreLoss = kShotPenalty;  // shooting one costs points, not a life
    return result;
}

HitResult ProtectedObject::OnCollision()
{
    m_active = false;
    HitResult result;
    result.damage = 15.0f;
    result.warnings = 1;
    return result;
}
