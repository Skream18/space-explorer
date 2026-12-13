#include "systems/AudioManager.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "util/MathUtils.h"
#include "util/Random.h"

namespace
{
constexpr int kSampleRate = 44100;
constexpr float kTwoPi = 2.0f * MathUtils::kPi;

// Builds a sound 'seconds' long by asking 'sample' for the value (-1..1) at
// each moment t (in seconds). Templates let us pass any function in.
template <typename SampleFunction>
Sound Synthesise(float seconds, SampleFunction sample)
{
    const auto count = static_cast<unsigned int>(seconds * kSampleRate);
    std::vector<short> samples(count);
    for (unsigned int i = 0; i < count; ++i)
    {
        const float t = static_cast<float>(i) / kSampleRate;
        const float value = std::clamp(sample(t), -1.0f, 1.0f);
        samples[i] = static_cast<short>(value * 32000.0f);
    }

    Wave wave{};
    wave.frameCount = count;
    wave.sampleRate = kSampleRate;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples.data();
    return LoadSoundFromWave(wave);  // raylib copies the data, so 'samples' may go
}

// Fades in over 'attack' seconds and out over the last 'release' seconds, so
// sounds start and stop without a click.
float Envelope(float t, float length, float attack, float release)
{
    const float in = std::min(1.0f, t / attack);
    const float out = std::clamp((length - t) / release, 0.0f, 1.0f);
    return in * out;
}

// "Brown" noise: random steps that wander, giving a deep roar (rockets, wind).
class BrownNoise
{
public:
    explicit BrownNoise(unsigned int seed) : m_random(seed) {}
    float Next()
    {
        m_value = (m_value + m_random.Range(-0.08f, 0.08f)) * 0.995f;
        return m_value * 3.0f;
    }

private:
    Random m_random;
    float m_value = 0.0f;
};

// A loop must end where it started, or it clicks each time it repeats. We
// fade the end of the sound into a copy of its beginning.
template <typename SampleFunction>
Sound SynthesiseLoop(float seconds, SampleFunction sample)
{
    const float blend = 0.25f;
    std::vector<float> raw(static_cast<std::size_t>((seconds + blend) * kSampleRate));
    for (std::size_t i = 0; i < raw.size(); ++i) raw[i] = sample(static_cast<float>(i) / kSampleRate);

    const auto length = static_cast<std::size_t>(seconds * kSampleRate);
    const auto overlap = raw.size() - length;
    return Synthesise(seconds, [&](float t) {
        const auto i = std::min(static_cast<std::size_t>(t * kSampleRate), length - 1);
        if (i >= overlap) return raw[i];
        const float mix = static_cast<float>(i) / static_cast<float>(overlap);
        return raw[i] * mix + raw[length + i] * (1.0f - mix);
    });
}
}  // namespace

AudioManager::AudioManager()
{
    InitAudioDevice();
    m_ready = IsAudioDeviceReady();
    if (!m_ready)
    {
        TraceLog(LOG_WARNING, "AUDIO: no audio device - the game will be silent");
        return;
    }

    using E = Effect;
    const auto slot = [this](E e) -> Sound& { return m_effects[static_cast<std::size_t>(e)]; };

    // Countdown beep: a pure 880 Hz tone (the note A5).
    slot(E::Beep) = Synthesise(0.16f, [](float t) {
        return 0.5f * std::sin(kTwoPi * 880.0f * t) * Envelope(t, 0.16f, 0.005f, 0.05f);
    });

    // Laser: a tone that sweeps quickly downwards ("pew").
    slot(E::Laser) = Synthesise(0.14f, [](float t) {
        const float frequency = 1500.0f - 9000.0f * t;
        const float tone = std::sin(kTwoPi * frequency * t) > 0.0f ? 1.0f : -1.0f;  // square wave
        return 0.22f * tone * Envelope(t, 0.14f, 0.002f, 0.1f);
    });

    // Hit: a short crunch of noise.
    {
        Random random(3);
        slot(E::Hit) = Synthesise(0.35f, [&random](float t) {
            return 0.7f * random.Range(-1.0f, 1.0f) * std::exp(-12.0f * t);
        });
    }

    // Explosion: a long, deep roar that dies away.
    {
        BrownNoise noise(5);
        slot(E::Explosion) = Synthesise(2.2f, [&noise](float t) {
            return noise.Next() * std::exp(-1.8f * t) * Envelope(t, 2.2f, 0.004f, 0.3f);
        });
    }

    // Warning: two alternating tones, like an alarm.
    slot(E::Warning) = Synthesise(0.6f, [](float t) {
        const float frequency = std::fmod(t, 0.3f) < 0.15f ? 660.0f : 440.0f;
        return 0.35f * std::sin(kTwoPi * frequency * t) * Envelope(t, 0.6f, 0.01f, 0.05f);
    });

    // Separation: a dull thump followed by a hiss.
    {
        Random random(9);
        slot(E::Separation) = Synthesise(0.9f, [&random](float t) {
            const float thump = std::sin(kTwoPi * 60.0f * t) * std::exp(-10.0f * t);
            const float hiss = random.Range(-1.0f, 1.0f) * 0.25f * std::exp(-4.0f * t);
            return 0.8f * thump + hiss;
        });
    }

    // Loops.
    {
        BrownNoise noise(7);
        m_loops[static_cast<std::size_t>(Loop::Rumble)] = SynthesiseLoop(3.0f, [&noise](float) { return noise.Next(); });
    }
    {
        BrownNoise noise(11);
        m_loops[static_cast<std::size_t>(Loop::Engine)] = SynthesiseLoop(3.0f, [&noise](float t) {
            return 0.5f * noise.Next() + 0.15f * std::sin(kTwoPi * 55.0f * t);  // hiss + low hum
        });
    }
}

AudioManager::~AudioManager()
{
    if (!m_ready) return;
    for (Sound& sound : m_effects) UnloadSound(sound);
    for (Sound& sound : m_loops) UnloadSound(sound);
    CloseAudioDevice();
}

void AudioManager::Play(Effect effect, float volume, float pitch)
{
    if (!m_ready || m_muted) return;
    const Sound& sound = m_effects[static_cast<std::size_t>(effect)];
    SetSoundVolume(sound, volume);
    SetSoundPitch(sound, pitch);
    PlaySound(sound);
}

void AudioManager::KeepLoop(Loop loop, float volume)
{
    LoopState& state = m_loopStates[static_cast<std::size_t>(loop)];
    state.wanted = std::max(state.wanted, volume);
}

void AudioManager::Update(float deltaSeconds)
{
    if (!m_ready) return;

    for (std::size_t i = 0; i < m_loops.size(); ++i)
    {
        LoopState& state = m_loopStates[i];
        const float target = m_muted ? 0.0f : state.wanted;
        state.current = MathUtils::Damp(state.current, target, 4.0f, deltaSeconds);
        state.wanted = 0.0f;  // must be asked for again next frame

        const Sound& sound = m_loops[i];
        if (state.current > 0.01f)
        {
            if (!IsSoundPlaying(sound)) PlaySound(sound);  // restart = loop
            SetSoundVolume(sound, state.current);
        }
        else if (IsSoundPlaying(sound))
        {
            StopSound(sound);
        }
    }
}
