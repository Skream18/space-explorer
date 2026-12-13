#pragma once
// =============================================================================
//  ModelResource - owns one 3D model that lives on the graphics card.
//
//  OOP idea: RAII again. raylib gives us a plain 'Model' struct that we must
//  remember to free with UnloadModel(). Wrapping it in a class whose destructor
//  calls UnloadModel() means we can never forget, and never free it twice.
// =============================================================================

#include <string>

#include "raylib.h"

class ModelResource
{
public:
    // Loads a model file (.glb, .gltf, .obj). Check IsValid() afterwards.
    explicit ModelResource(const std::string& path);

    // Takes ownership of a mesh built in code (already uploaded to the GPU).
    explicit ModelResource(const Mesh& mesh);

    ~ModelResource();

    // One owner only: copying would lead to the model being freed twice.
    ModelResource(const ModelResource&) = delete;
    ModelResource& operator=(const ModelResource&) = delete;

    bool IsValid() const { return m_valid; }
    const Model& Get() const { return m_model; }

    // The smallest box containing every vertex, in the file's own units.
    BoundingBox Bounds() const;

    // Makes every part of the model draw with the given shader (lighting).
    void SetShader(const Shader& shader);

    // Puts an image on the model. The texture stays owned by the caller.
    void SetTexture(const Texture2D& texture);

private:
    Model m_model{};
    bool  m_valid = false;
};
