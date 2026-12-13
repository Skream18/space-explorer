#pragma once
// =============================================================================
//  HitResult - what happens to the player when an obstacle is shot or hit.
//
//  Operator overloading: 'total += result' adds several results together, which
//  reads naturally for a small value type like this.
// =============================================================================

struct HitResult
{
    int   score = 0;
    float damage = 0.0f;
    int   warnings = 0;  // lives lost for harming satellites
    int   rescues = 0;   // astronauts picked up

    HitResult& operator+=(const HitResult& other)
    {
        score += other.score;
        damage += other.damage;
        warnings += other.warnings;
        rescues += other.rescues;
        return *this;
    }
};
