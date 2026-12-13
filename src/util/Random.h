#pragma once
// =============================================================================
//  Random - a small wrapper around the C++ standard random number generator.
//
//  OOP idea: encapsulation. The awkward details of <random> (engines,
//  distributions) are hidden inside the class; the rest of the game just asks
//  for "a number between A and B".
// =============================================================================

#include <random>

class Random
{
public:
    // With no seed given, std::random_device picks a different one each run.
    explicit Random(unsigned int seed = std::random_device{}()) : m_engine(seed) {}

    // A decimal number from min to max.
    float Range(float min, float max)
    {
        std::uniform_real_distribution<float> distribution(min, max);
        return distribution(m_engine);
    }

    // A whole number from min to max, both included.
    int Range(int min, int max)
    {
        std::uniform_int_distribution<int> distribution(min, max);
        return distribution(m_engine);
    }

    // True with the given probability (0.25f = one time in four).
    bool Chance(float probability) { return Range(0.0f, 1.0f) < probability; }

private:
    std::mt19937 m_engine;  // the "Mersenne Twister": fast, good-quality randomness
};
