#pragma once
// TextureResource - RAII owner of one image on the graphics card.

#include <string>

#include "raylib.h"

class TextureResource
{
public:
    // Loads from a file.
    explicit TextureResource(const std::string& path) : m_texture(LoadTexture(path.c_str())) { Smooth(); }
    // Uploads an image made in code (the caller still owns the Image).
    explicit TextureResource(const Image& image) : m_texture(LoadTextureFromImage(image)) { Smooth(); }
    ~TextureResource() { if (IsValid()) UnloadTexture(m_texture); }

    TextureResource(const TextureResource&) = delete;
    TextureResource& operator=(const TextureResource&) = delete;

    bool IsValid() const { return m_texture.id != 0; }
    const Texture2D& Get() const { return m_texture; }

private:
    void Smooth() { if (IsValid()) SetTextureFilter(m_texture, TEXTURE_FILTER_BILINEAR); }

    Texture2D m_texture{};
};
