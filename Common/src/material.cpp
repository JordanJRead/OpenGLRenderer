#include "material.hpp"
#include "assetmanager.hpp"
#include <vector>

template <typename T, size_t N>
static std::array<std::reference_wrapper<T>, N>
spanToArrayStrippingConst(std::span<const std::reference_wrapper<T>, N>& span) {
    return [&]<std::size_t... Is>(std::index_sequence<Is...>) {
        return std::array<T, N>{ span[Is]... };
    }(std::make_index_sequence<N>());
}

UIProperties Material::assetSaveToMetadata(const std::filesystem::path& path) {
#error TODO
}

Material Material::fromAssetFile(const std::filesystem::path& path,
                                 UIProperties&                metaProperties,
                                 const AssetManager&          assetManager) {
    std::ifstream dataFile{ path };
    UIProperties  dataProperties{ JSON::parse(path) };

    return createFromDataProperties(dataProperties, assetManager);
}

Material Material::fromAssetFile(
  const std::filesystem::path& path,
  std::span<std::reference_wrapper<const Texture2D>, TextureTypes::max>
    textures) {
    std::ifstream dataFile{ path };
    UIProperties  dataProperties{ JSON::parse(path) };

    return createFromDataProperties(dataProperties, textures);
}

Material Material::createFromDataProperties(
  std::span<const std::reference_wrapper<const Texture2D>, TextureTypes::max>
    textures) {
    UIProperties empty{};
    return createFromDataProperties(empty, textures);
}

Material Material::createFromDataProperties(
  UIProperties& properties,
  std::span<const std::reference_wrapper<const Texture2D>, TextureTypes::max>
    textures) {
    glm::vec3 diffuseColor{
        properties.getOrCreate<UIProperty::Type::colour_type>(
          "Diffuse color")
    };
    glm::vec3 specularColor{
        properties.getOrCreate<UIProperty::Type::colour_type>(
          "Diffuse color")
    };
    float specularExponent{
        (float)properties.getOrCreate<UIProperty::Type::double_type>(
          "Diffuse color")
    };

    return Material{
        .mDiffuseColour    = diffuseColor,
        .mSpecularColour   = specularColor,
        .mSpecularExponent = specularExponent,
        .mTextures
        = spanToArrayStrippingConst<const Texture2D, TextureTypes::max>(
          textures)
    };
}

Material Material::createFromDataProperties(UIProperties&       properties,
                                            const AssetManager& assetManager) {

    std::vector<std::reference_wrapper<const Texture2D>> textures;
    textures.reserve(TextureTypes::max);

    for (TextureTypes::Type type{ (TextureTypes::Type)0 };
         type < TextureTypes::Type::max; ((int&)type)++) {
        xg::Guid textureGUID{
            properties.getOrCreate<UIProperty::Type::texture_asset_type>(
              TextureTypes::names[(int)type])
        };
        textures.emplace_back(
          assetManager.getAsset<AssetManager::Type::texture>(textureGUID));
    }
    return createFromDataProperties(
      properties,
      std::span<std::reference_wrapper<const Texture2D>, TextureTypes::max>{
        textures.begin(), (size_t)TextureTypes::max });
}

void Material::updateFromProperties(UIProperties&       properties,
                                    const AssetManager& assetManager) {
    *this = createFromDataProperties(properties, assetManager);
}
