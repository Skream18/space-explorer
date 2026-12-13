#pragma once
// Asteroid - a rock: the thing you SHOULD shoot. Three sizes.

#include "objects/Obstacle.h"

class Asteroid : public Obstacle
{
public:
    enum class Size { Small = 1, Medium = 2, Large = 3 };

    Asteroid(Size size, const ModelResource* model);

    bool IsProtected() const override { return false; }
    HitResult OnShot() override;
    HitResult OnCollision() override;
    Color DebrisColor() const override { return {165, 145, 125, 255}; }

    // Called before each spawn: a rock that was damaged must start fresh.
    void Repair() { m_hitPoints = static_cast<int>(m_size); }

protected:
    void DrawShape() const override;

private:
    Size m_size;
    int  m_hitPoints = 1;
};
