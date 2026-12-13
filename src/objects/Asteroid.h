#pragma once
// =============================================================================
//  Asteroid - a rock: the thing you SHOULD shoot. Three sizes:
//      small 1 hit, medium 3 hits, large 5 hits.
//  Every hit that does not destroy it opens more glowing cracks and darkens
//  the rock, so you can see how close it is to breaking.
// =============================================================================

#include <vector>

#include "objects/Obstacle.h"

class Asteroid : public Obstacle
{
public:
    enum class Size { Small = 1, Medium = 2, Large = 3 };

    Asteroid(Size size, const ModelResource* model);

    bool IsProtected() const override { return false; }
    HitResult OnShot() override;
    HitResult OnCollision() override;
    Color DebrisColor() const override { return {190, 170, 150, 255}; }
    void Draw() const override;  // the rock, then its cracks

    // Called before each spawn: a rock that was damaged must start fresh.
    void Repair() { m_hitPoints = MaxHits(); }

protected:
    void DrawShape() const override;
    Color Tint() const override;

private:
    int MaxHits() const;
    float Damage() const;  // 0 = untouched, 1 = about to break
    void DrawCracks() const;

    Size m_size;
    int  m_hitPoints = 1;
    // Each crack is a wiggly line of points on a sphere of radius 1.
    std::vector<std::vector<Vector3>> m_cracks;
};
