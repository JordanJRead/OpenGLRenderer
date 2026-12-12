#ifndef MODEL_HPP
#define MODEL_HPP

#include "shadedmesh.hpp"
#include "sharedref.hpp"
#include <filesystem>
#include <functional>
#include <span>

class AssetManager;
class UIProperties;

class Model {
public:
    struct AssetStash {
        std::vector<xg::Guid> mShadedMeshGuids;
    };

    Model(std::span<SharedRef<ShadedMesh>> shadedMeshes);
    static std::pair<Model, AssetStash>
                 fromAssetFile(const std::filesystem::path& path,
                               UIProperties&                metaProperties,
                               const AssetManager&          assetManager);
    AssetStash   updateFromProperties(UIProperties&       properties,
                                      const AssetManager& assetManager);
    UIProperties assetSaveToMetadata(const std::filesystem::path& path,
                                     const AssetStash&            stash);

private:
    std::vector<SharedRef<ShadedMesh>> mShadedMeshes;
};

#endif