#include "objects/GameObject.h"

#include "raymath.h"  // Vector3Distance

bool GameObject::Overlaps(const GameObject& other) const
{
    // Two spheres touch when the distance between their centres is less than
    // the sum of their radii.
    return Vector3Distance(m_position, other.m_position) < (m_radius + other.m_radius);
}
