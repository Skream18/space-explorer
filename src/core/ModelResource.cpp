#include "core/ModelResource.h"

#include <algorithm>  // std::min, std::max

ModelResource::ModelResource(const std::string& path)
{
    m_model = LoadModel(path.c_str());

    // raylib signals a failed load with a model that has no meshes.
    m_valid = (m_model.meshCount > 0 && m_model.meshes != nullptr);
}

ModelResource::ModelResource(const Mesh& mesh)
    : m_model(LoadModelFromMesh(mesh))
    , m_valid(true)
{
}

void ModelResource::SetShader(const Shader& shader)
{
    for (int i = 0; i < m_model.materialCount; ++i)
    {
        m_model.materials[i].shader = shader;
    }
}

void ModelResource::SetTexture(const Texture2D& texture)
{
    for (int i = 0; i < m_model.materialCount; ++i)
    {
        m_model.materials[i].maps[MATERIAL_MAP_DIFFUSE].texture = texture;
    }
}

ModelResource::~ModelResource()
{
    if (m_valid)
    {
        UnloadModel(m_model);
    }
}

BoundingBox ModelResource::Bounds() const
{
    // Start with an "inside-out" box and grow it to fit each mesh.
    BoundingBox total = {{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}};

    for (int i = 0; i < m_model.meshCount; ++i)
    {
        const BoundingBox box = GetMeshBoundingBox(m_model.meshes[i]);
        total.min.x = std::min(total.min.x, box.min.x);
        total.min.y = std::min(total.min.y, box.min.y);
        total.min.z = std::min(total.min.z, box.min.z);
        total.max.x = std::max(total.max.x, box.max.x);
        total.max.y = std::max(total.max.y, box.max.y);
        total.max.z = std::max(total.max.z, box.max.z);
    }
    return total;
}
