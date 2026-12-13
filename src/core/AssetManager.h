#pragma once
// =============================================================================
//  AssetManager - loads models from disk once and shares them.
//
//  The first time a screen asks for "assets/models/shuttle.glb" the file is
//  loaded; later requests get the same copy back, so nothing is loaded twice.
//
//  If a file is missing, GetModel() returns nullptr and prints a clear message.
//  The caller then uses its built-in (procedural) fallback instead of crashing.
//
//  OOP ideas: encapsulation (the cache is private) and composition (the
//  manager owns many ModelResource objects through unique_ptr).
// =============================================================================

#include <memory>
#include <string>
#include <unordered_map>

#include "core/ModelResource.h"
#include "core/TextureResource.h"

class AssetManager
{
public:
    AssetManager();   // loads the lighting shader (needs an open window)
    ~AssetManager();
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    // Returns the loaded model, or nullptr if the file is missing or broken.
    // The pointer is NON-owning: the AssetManager keeps ownership.
    const ModelResource* GetModel(const std::string& path);

    // Applies the game's lighting shader to a model built in code.
    void ApplyLighting(ModelResource& model) const;

    // A soft round dot, made in code, used by every particle effect.
    const Texture2D& SoftDot() const { return m_softDot->Get(); }

private:
    Shader m_lighting{};
    bool   m_hasLighting = false;
    std::unique_ptr<TextureResource> m_softDot;

    // Key = file path. A null entry remembers "we tried and it failed", so a
    // missing file is reported only once instead of every frame.
    std::unordered_map<std::string, std::unique_ptr<ModelResource>> m_models;
};
