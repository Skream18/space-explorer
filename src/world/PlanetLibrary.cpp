#include "world/PlanetLibrary.h"

#include "rlgl.h"
#include "util/Lighting.h"
#include "world/PlanetMeshFactory.h"

PlanetShader::PlanetShader(const std::string& fragmentFile)
{
    const char* vertex = "assets/shaders/planet.vs";
    if (FileExists(vertex) && FileExists(fragmentFile.c_str()))
    {
        m_shader = LoadShader(vertex, fragmentFile.c_str());
        m_valid = m_shader.id != rlGetShaderIdDefault();
    }
    if (!m_valid)
    {
        TraceLog(LOG_WARNING, "ASSETS: shader '%s' unavailable", fragmentFile.c_str());
        return;
    }
    m_view = GetShaderLocation(m_shader, "viewPos");
    m_rim = GetShaderLocation(m_shader, "rimColor");
    m_shine = GetShaderLocation(m_shader, "shine");
    SetShaderValue(m_shader, GetShaderLocation(m_shader, "sunDirection"), &Lighting::kSunDirection,
                   SHADER_UNIFORM_VEC3);
}

PlanetShader::~PlanetShader()
{
    if (m_valid) UnloadShader(m_shader);
}

void PlanetShader::Set(Vector3 viewPosition, Color rim, float shine) const
{
    if (!m_valid) return;
    const Vector3 colour = {rim.r / 255.0f, rim.g / 255.0f, rim.b / 255.0f};
    SetShaderValue(m_shader, m_view, &viewPosition, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_shader, m_rim, &colour, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_shader, m_shine, &shine, SHADER_UNIFORM_FLOAT);
}

template <typename Paint>
const Texture2D& PlanetLibrary::Texture(const char* file, Paint paint)
{
    if (FileExists(file))
    {
        auto loaded = std::make_unique<TextureResource>(std::string(file));
        if (loaded->IsValid())
        {
            m_textures.push_back(std::move(loaded));
            return m_textures.back()->Get();
        }
    }
    TraceLog(LOG_WARNING, "ASSETS: '%s' not found - painting it in code", file);
    Image image = paint();
    m_textures.push_back(std::make_unique<TextureResource>(image));
    UnloadImage(image);
    return m_textures.back()->Get();
}

const ModelResource* PlanetLibrary::Keep(const Mesh& mesh, const Texture2D* texture, const PlanetShader* shader)
{
    auto model = std::make_unique<ModelResource>(mesh);
    if (texture != nullptr) model->SetTexture(*texture);
    if (shader != nullptr && shader->IsValid()) model->SetShader(shader->Get());
    m_models.push_back(std::move(model));
    return m_models.back().get();
}

PlanetLibrary::PlanetLibrary()
{

    struct Spec { PlanetKind kind; const char* file; Color rim; float shine; bool halo; };
    const Spec specs[] = {
        {PlanetKind::Earth, "assets/textures/earth_day.jpg", {80, 150, 255, 255}, 0.5f, true},
        {PlanetKind::Mars, "assets/textures/mars.jpg", {210, 120, 80, 255}, 0.0f, true},
        {PlanetKind::Jupiter, "assets/textures/jupiter.jpg", {190, 160, 120, 255}, 0.0f, false},
        {PlanetKind::Saturn, "assets/textures/saturn.jpg", {200, 180, 130, 255}, 0.0f, false},
        {PlanetKind::Moon, "assets/textures/moon.jpg", {0, 0, 0, 255}, 0.0f, false},
    };
    for (const Spec& spec : specs)
    {
        const Texture2D& skin = Texture(spec.file, [&] { return PlanetTextureFactory::Surface(spec.kind); });
        PlanetVisual& visual = m_visuals[static_cast<std::size_t>(spec.kind)];
        visual.surface = Keep(PlanetMeshFactory::Sphere(48, 64), &skin, &m_surfaceShader);
        visual.rim = spec.rim;
        visual.shine = spec.shine;
        visual.halo = spec.halo;
    }

    const Texture2D& clouds =
        Texture("assets/textures/earth_clouds.png", [] { return PlanetTextureFactory::EarthClouds(); });
    m_visuals[static_cast<std::size_t>(PlanetKind::Earth)].clouds =
        Keep(PlanetMeshFactory::Sphere(48, 64), &clouds, &m_cloudShader);

    const Texture2D& ring =
        Texture("assets/textures/saturn_ring.png", [] { return PlanetTextureFactory::SaturnRing(); });
    m_visuals[static_cast<std::size_t>(PlanetKind::Saturn)].ring =
        Keep(PlanetMeshFactory::Ring(1.3f, 2.25f, 96), &ring, nullptr);

    m_halo = Keep(PlanetMeshFactory::Sphere(48, 64), nullptr, &m_haloShader);

    const Texture2D& sun = Texture("assets/textures/sun.jpg", [] { return PlanetTextureFactory::SunSurface(); });
    m_sun = Keep(PlanetMeshFactory::Sphere(24, 32), &sun, nullptr);

    Image glow = GenImageGradientRadial(256, 256, 0.0f, {255, 230, 180, 255}, {255, 170, 80, 0});
    m_glow = std::make_unique<TextureResource>(glow);
    UnloadImage(glow);
}
