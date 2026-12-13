#include "objects/LaunchTower.h"

#include <initializer_list>

namespace
{
const Color kSteel = {150, 62, 44, 255};   // the tower's red-orange paint
const Color kGrey  = {120, 122, 126, 255};
constexpr float kHalf = 1.6f;              // half the tower's width
constexpr float kBeam = 0.18f;
}

void LaunchTower::Draw() const
{
    const Vector3 p = m_position;

    // Four corner posts.
    for (float sx : {-kHalf, kHalf})
    {
        for (float sz : {-kHalf, kHalf})
        {
            DrawCube({p.x + sx, p.y + kHeight * 0.5f, p.z + sz}, kBeam, kHeight, kBeam, kSteel);
        }
    }

    // A floor every 3 units, with a diagonal brace on each side.
    for (float y = 3.0f; y < kHeight; y += 3.0f)
    {
        DrawCube({p.x, p.y + y, p.z}, kHalf * 2.0f, kBeam, kHalf * 2.0f, kSteel);
        DrawLine3D({p.x - kHalf, p.y + y - 3.0f, p.z + kHalf}, {p.x + kHalf, p.y + y, p.z + kHalf}, kSteel);
        DrawLine3D({p.x - kHalf, p.y + y - 3.0f, p.z - kHalf}, {p.x + kHalf, p.y + y, p.z - kHalf}, kSteel);
    }

    // Crew access arm reaching towards the shuttle, and a lightning mast on top.
    DrawCube({p.x, p.y + 16.0f, p.z + kHalf + 1.6f}, 0.9f, 0.9f, 3.2f, kGrey);
    DrawCube({p.x, p.y + kHeight + 3.0f, p.z}, 0.15f, 6.0f, 0.15f, kGrey);
}
