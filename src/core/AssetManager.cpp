#include "core/AssetManager.h"

#include "raylib.h"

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
            TraceLog(LOG_INFO, "ASSETS: loaded '%s'", path.c_str());
        }
    }

    const ModelResource* result = model.get();
    m_models.emplace(path, std::move(model));
    return result;
}
