#ifndef ASSET_MANAGER_HPP
#define ASSET_MANAGER_HPP

#include "asset.hpp"
#include "texture2d.hpp"
#include "uniqueref.hpp"
#include <array>
#include <filesystem>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class AssetManager {
public:
    static AssetManager& instance();
    const Texture2D&     fetchTexture(const xg::Guid& guid) const;
    void loadFromDirectory(const std::filesystem::path& directory);

private:
    std::unordered_map<xg::Guid, UniqueRef<Asset<Texture2D>>> mTextures;
    Texture2D                                                 mErrorTexture{
        "assets/images/missing.png"
    }; // TODO installer stuff
    static inline const std::unordered_set<std::filesystem::path>
      sTextureExtensions{ ".png", ".jpg", ".jpeg", ".tga" };
};

#endif