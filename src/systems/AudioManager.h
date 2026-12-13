#pragma once
// =============================================================================
//  AudioManager - every sound in the game, made in code at start-up.
//
//  No sound files are needed: each sound is calculated sample by sample from
//  simple maths (sine waves for tones, random numbers for noise), the same way
//  a synthesiser works. If the computer has no audio device, everything here
//  quietly does nothing and the game runs silently.
//
//  Two kinds of sound:
//   * one-shot effects (Play): a beep, a laser shot, an explosion;
//   * loops (KeepLoop): engine rumble that plays as long as a screen keeps
//     asking for it every frame, and fades out when it stops asking.
//
//  OOP ideas: RAII (opens and closes the audio device, frees every sound),
//  encapsulation (callers only see the two enums and a few functions).
// =============================================================================

#include <array>
#include <cstddef>

#include "raylib.h"

class AudioManager
{
public:
    enum class Effect { Beep, Laser, Hit, Explosion, Warning, Separation, Count };
    enum class Loop { Rumble, Engine, Count };

    AudioManager();
    ~AudioManager();
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    // 'pitch' 1 = normal; slightly random pitches stop repeats sounding robotic.
    void Play(Effect effect, float volume = 1.0f, float pitch = 1.0f);

    // Call every frame while the loop should be heard.
    void KeepLoop(Loop loop, float volume);

    // Call once per frame (Game does this): fades loops, handles muting.
    void Update(float deltaSeconds);

    void ToggleMute() { m_muted = !m_muted; }
    bool IsMuted() const { return m_muted; }

private:
    struct LoopState
    {
        float wanted = 0.0f;   // volume asked for this frame
        float current = 0.0f;  // volume now (eases towards 'wanted')
    };

    bool m_ready = false;  // false if there is no audio device
    bool m_muted = false;
    std::array<Sound, static_cast<std::size_t>(Effect::Count)> m_effects{};
    std::array<Sound, static_cast<std::size_t>(Loop::Count)> m_loops{};
    std::array<LoopState, static_cast<std::size_t>(Loop::Count)> m_loopStates{};
};
