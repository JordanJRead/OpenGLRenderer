#ifndef SHADED_MESH_HPP
#define SHADED_MESH_HPP

#include "material.hpp"
#include "mesh.hpp"
#include "sharedref.hpp"

class AssetManager;

class ShadedMesh {
public:
    struct AssetStash {
        xg::Guid mMeshGuid;
        xg::Guid mMaterialGuid;
    };

    SharedRef<Mesh>     mMesh;
    SharedRef<Material> mMaterial;

public:
    static std::pair<ShadedMesh, AssetStash>
    fromAssetFile(const std::filesystem::path& path,
                  UIProperties&                metaProperties,
                  const AssetManager&          assetManager);

    ShadedMesh::AssetStash
    updateFromProperties(UIProperties&       properties,
                         const AssetManager& assetManager);

    UIProperties assetSaveToMetadata(const std::filesystem::path& path,
                                     const AssetStash&            stash);
};

#endif