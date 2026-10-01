#include "assetmanager.hpp"
#include <iostream>
#include <memory>

AssetManager& AssetManager::instance() {
    static AssetManager assetManager;
    return assetManager;
}

const Texture2D& AssetManager::fetchTexture(const xg::Guid& guid) const {
    const auto& foundTexture{ mTextures.find(guid) };
    if (foundTexture != mTextures.end()) {
        return foundTexture->second->getData();
    }
    return mErrorTexture;
}

void AssetManager::loadFromDirectory(const std::filesystem::path& directory) {
    // TODO recursive
    for (const auto& item : std::filesystem::directory_iterator{ directory }) {
        if (item.path().has_extension()) {
            const auto& extension{ item.path().extension() };
            if (sTextureExtensions.count(extension)) {
                std::filesystem::path metaPath{
                    AssetMetadata::dataPathToMetadataPath(item.path())
                };
                if (!std::filesystem::is_regular_file(metaPath)) {
                    std::cerr << "Could not find asset meta file " << metaPath
                              << "; this asset must be imported to use!\n";
                } else {
                    std::unique_ptr<Asset<Texture2D>> asset{
                        std::make_unique<Asset<Texture2D>>(
                          Asset<Texture2D>::fromFile(item.path()))
                    };
                    mTextures.emplace(asset->getGuid(), std::move(asset));
                }
            }
        } else if (item.is_directory()
                   && item.path().stem().string()[0] != '.') {
            loadFromDirectory(item.path());
        }
    }
}