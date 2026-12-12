#ifndef MATERIAL_H
#define MATERIAL_H

#include "glm/glm.hpp"
#include "texture2d.hpp"
#include "texturetypes.hpp"
#include <functional>
#include <span>

class AssetManager;

class Material {
public:
    glm::vec3 mDiffuseColour;
    glm::vec3 mSpecularColour;
    float     mSpecularExponent{ 32.0 };
    std::array<std::reference_wrapper<const Texture2D>,
               (int)TextureTypes::Type::max>
      mTextures;

public:
    static Material fromAssetFile(const std::filesystem::path& path,
                                  UIProperties&                metaProperties,
                                  const AssetManager&          assetManager);

    static Material fromAssetFile(
      const std::filesystem::path& path,
      std::span<std::reference_wrapper<const Texture2D>, TextureTypes::max>
        textures);

    void updateFromProperties(UIProperties&       dataProperties,
                              const AssetManager& assetManager);

    UIProperties assetSaveToMetadata(const std::filesystem::path& path);

    static Material createFromDataProperties(
      UIProperties& properties,
      std::span<const std::reference_wrapper<const Texture2D>,
                TextureTypes::max>
        textures);
    static Material createFromDataProperties(UIProperties&       properties,
                                             const AssetManager& assetManager);
    static Material createFromDataProperties(
      std::span<const std::reference_wrapper<const Texture2D>,
                TextureTypes::max>
        textures);
};

#endif