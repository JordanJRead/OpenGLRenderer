#ifndef MESH_HPP
#define MESH_HPP

#include "OpenGLObjects/BUF.hpp"
#include "OpenGLObjects/VAO.hpp"
#include <filesystem>
#include <span>

class AssetManager;
class UIProperties;

class Mesh {
public:
    Mesh(Mesh&&) = default;

    static Mesh fromAssetFile(const std::filesystem::path& filePath,
                              const UIProperties&          metaProperties,
                              const AssetManager&          assetManager);
    Mesh(const std::filesystem::path& filePath);
    UIProperties assetSaveToMetadata(const std::filesystem::path& path);
    void         bindVertexArray() const;
    size_t       getIndexCount() const;

    Mesh& operator=(Mesh&&) noexcept = default;

    void create(std::span<const float>        vertexData,
                std::span<const unsigned int> vertexIndices,
                std::span<const int>          vertexAttributeCounts);

    Mesh(std::span<const float>        vertexData,
         std::span<const unsigned int> vertexIndices,
         std::span<const int>          vertexAttributeCounts);

private:
    VAO    mVAO;
    BUF    mVBO;
    BUF    mIBO;
    size_t mIndexCount;
};

#endif
