#include "world/SpaceDust.h"

namespace
{
const Color kDustColor = {150, 170, 195, 110};
}

SpaceDust::SpaceDust(int count)
{
    m_specks.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i)
    {
        m_specks.push_back(RandomSpot(m_random.Range(kFarZ, kNearZ)));
    }
}

Vector3 SpaceDust::RandomSpot(float z)
{
    return {m_random.Range(-60.0f, 60.0f), m_random.Range(-40.0f, 40.0f), z};
}

void SpaceDust::Update(float deltaSeconds, float forwardSpeed)
{
    m_streakLength = forwardSpeed * 0.03f;

    for (Vector3& speck : m_specks)  // '&' = change the real speck, not a copy
    {
        speck.z += forwardSpeed * deltaSeconds;
        if (speck.z > kNearZ)
        {
            speck = RandomSpot(kFarZ);  // recycle it at the far end
        }
    }
}

void SpaceDust::Draw() const
{
    for (const Vector3& speck : m_specks)
    {
        DrawLine3D(speck, {speck.x, speck.y, speck.z - m_streakLength}, kDustColor);
    }
}
