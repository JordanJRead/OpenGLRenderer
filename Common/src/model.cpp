#include "model.hpp"

#include "assetmanager.hpp"
#include "crossguid/guid.hpp"
#include "uiproperties.hpp"
#include <iostream>
#include <string>
#include <vector>

Model::Model(std::span<SharedRef<ShadedMesh>> shadedMeshes)
: mShadedMeshes{ shadedMeshes.begin(), shadedMeshes.end() } {
}

std::pair<Model, Model::AssetStash>
Model::fromAssetFile(const std::filesystem::path& path,
                     UIProperties&                metaProperties,
                     const AssetManager&          assetManager) {
    std::ifstream     file{ path };
    JSON              fileJSON{ JSON::parse(file) };
    std::vector<JSON> jsonShadedMeshes{ fileJSON.at("shadedmeshes") };

    std::vector<SharedRef<ShadedMesh>> shadedMeshes;
    Model::AssetStash                  stash;

    for (const JSON& jsonShadedMesh : jsonShadedMeshes) {
        xg::Guid guid{ (std::string)jsonShadedMesh };
        shadedMeshes.emplace_back(
          assetManager.getAsset<AssetManager::Type::shaded_mesh>(guid).mData);
        stash.mShadedMeshGuids.emplace_back(guid);
    }
    return { Model{ shadedMeshes }, {} };
}

Model::AssetStash
Model::updateFromProperties(UIProperties&       properties,
                            const AssetManager& assetManager) {
#error TODO
}

UIProperties Model::assetSaveToMetadata(const std::filesystem::path& path,
                                        const Model::AssetStash&     stash) {
    std::ofstream file{ path };

    JSON outJSON{ JSON::object() };
    outJSON["shadedmeshes"] = JSON::object();

    for (size_t i{ 0 }; i < mShadedMeshes.size(); ++i) {
        outJSON.at("shadedmeshes")[i] = stash.mShadedMeshGuids[i];
    }

    file << outJSON;

    return UIProperties{};
}