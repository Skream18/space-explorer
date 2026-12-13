#include "core/AssetManager.h"

#include "raylib.h"
#include "rlgl.h"

AssetManager::AssetManager()
{
    Image dot = GenImageGradientRadial(64, 64, 0.0f, {255, 255, 255, 255}, {255, 255, 255, 0});
    m_softDot = std::make_unique<TextureResource>(dot);
    UnloadImage(dot);

    const char* vertex = "assets/shaders/lit.vs";
    const char* fragment = "assets/shaders/lit.fs";
    if (FileExists(vertex) && FileExists(fragment))
    {
        m_lighting = LoadShader(vertex, fragment);
        // If compiling fails raylib hands back its default shader instead.
        m_hasLighting = m_lighting.id != rlGetShaderIdDefault();
    }
    if (!m_hasLighting)
    {
        TraceLog(LOG_WARNING, "ASSETS: lighting shader unavailable - models are drawn unlit");
    }
}

AssetManager::~AssetManager()
{
    if (m_hasLighting)
    {
        UnloadShader(m_lighting);
    }
}

void AssetManager::ApplyLighting(ModelResource& model) const
{
    if (m_hasLighting)
    {
        model.SetShader(m_lighting);
    }
}

const ModelResource* AssetManager::GetModel(const std::string& path)
{
    // Already asked for this file before? Return what we got then.
    const auto found = m_models.find(path);
    if (found != m_models.end())
    {
        return found->second.get();
    }

    std::unique_ptr<ModelResource> model;

    if (!FileExists(path.c_str()))
    {
        TraceLog(LOG_WARNING, "ASSETS: '%s' not found - using the built-in fallback",
                 path.c_str());
    }
    else
    {
        model = std::make_unique<ModelResource>(path);
        if (!model->IsValid())
        {
            TraceLog(LOG_WARNING, "ASSETS: '%s' could not be loaded - using the built-in fallback",
                     path.c_str());
            model.reset();  // deletes the broken model straight away
        }
        else
        {
            ApplyLighting(*model);
            TraceLog(LOG_INFO, "ASSETS: loaded '%s'", path.c_str());
        }
    }

    const ModelResource* result = model.get();
    m_models.emplace(path, std::move(model));
    return result;
}
