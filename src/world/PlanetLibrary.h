#pragma once
// =============================================================================
//  PlanetLibrary - builds every planet's look ONCE and shares it.
//
//  Painting textures takes a moment, so it is done at start-up and reused by the
//  title screen and every flight. Texture files in assets/textures/ are used if
//  present; otherwise the surface is painted in code.
// =============================================================================

#include <array>
#include <memory>
#include <string>
#include <vector>

#include "core/ModelResource.h"
#include "core/TextureResource.h"
#include "world/PlanetTextureFactory.h"

// A small custom shader plus the locations of the values we feed it.
class PlanetShader
{
public:
    explicit PlanetShader(const std::string& fragmentFile);
    ~PlanetShader();
    PlanetShader(const PlanetShader&) = delete;
    PlanetShader& operator=(const PlanetShader&) = delete;

    bool IsValid() const { return m_valid; }
    const Shader& Get() const { return m_shader; }
    void Set(Vector3 viewPosition, Color rim, float shine) const;

private:
    Shader m_shader{};
    bool m_valid = false;
    int m_view = -1;
    int m_rim = -1;
    int m_shine = -1;
};

struct PlanetVisual
{
    const ModelResource* surface = nullptr;
    const ModelResource* clouds = nullptr;  // only Earth
    const ModelResource* ring = nullptr;    // only Saturn
    Color rim{0, 0, 0, 255};                // atmosphere colour
    float shine = 0.0f;
    bool  halo = false;
};

class PlanetLibrary
{
public:
    PlanetLibrary();

    const PlanetVisual& Visual(PlanetKind kind) const { return m_visuals[static_cast<std::size_t>(kind)]; }
    const ModelResource& Halo() const { return *m_halo; }
    const ModelResource& SunBall() const { return *m_sun; }
    const Texture2D& SunGlow() const { return m_glow->Get(); }

    const PlanetShader& SurfaceShader() const { return m_surfaceShader; }
    const PlanetShader& HaloShader() const { return m_haloShader; }

private:
    // Loads 'file', or uploads the image made by 'paint' if the file is missing.
    template <typename Paint>
    const Texture2D& Texture(const char* file, Paint paint);
    const ModelResource* Keep(const Mesh& mesh, const Texture2D* texture, const PlanetShader* shader);

    PlanetShader m_surfaceShader{"assets/shaders/planet.fs"};
    PlanetShader m_cloudShader{"assets/shaders/clouds.fs"};
    PlanetShader m_haloShader{"assets/shaders/atmosphere.fs"};

    std::vector<std::unique_ptr<TextureResource>> m_textures;
    std::vector<std::unique_ptr<ModelResource>> m_models;
    std::unique_ptr<TextureResource> m_glow;

    std::array<PlanetVisual, 5> m_visuals{};
    const ModelResource* m_halo = nullptr;
    const ModelResource* m_sun = nullptr;
};
