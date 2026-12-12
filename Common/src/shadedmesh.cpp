#include "shadedmesh.hpp"
#include "assetmanager.hpp"

std::pair<ShadedMesh, ShadedMesh::AssetStash>
ShadedMesh::fromAssetFile(const std::filesystem::path& path,
                          UIProperties&                metaProperties,
                          const AssetManager&          assetManager) {
    std::ifstream file{ path };
    UIProperties  dataProperties{ JSON::parse(file) };

    Asset<Mesh>& meshAsset{ assetManager.getAsset<AssetManager::Type::mesh>(
      dataProperties.getOrCreate<UIProperty::Type::mesh_asset_type>("mesh")) };

    Asset<Material>& materialAsset{
        assetManager.getAsset<AssetManager::Type::material>(
          dataProperties.getOrCreate<UIProperty::Type::material_asset_type>(
            "material"))
    };

    return {
        ShadedMesh{     meshAsset.mData,     materialAsset.mData },
        { meshAsset.getGuid(), materialAsset.getGuid() }
    };
}

ShadedMesh::AssetStash
ShadedMesh::updateFromProperties(UIProperties&       properties,
                                 const AssetManager& assetManager) {

    Asset<Mesh>& mesh{ assetManager.getAsset<AssetManager::Type::mesh>(
      properties.getOrCreate<UIProperty::Type::mesh_asset_type>("mesh")) };

    Asset<Material>& material{
        assetManager.getAsset<AssetManager::Type::material>(
          properties.getOrCreate<UIProperty::Type::material_asset_type>(
            "material"))
    };

    mMesh = mesh.mData;

    mMaterial = material.mData;

    return { mesh.getGuid(), material.getGuid() };
}

UIProperties ShadedMesh::assetSaveToMetadata(const std::filesystem::path& path,
                                             const AssetStash& stash) {
    std::ofstream file{ path };

    // TODO reuse
    UIProperties properties;
    properties.getOrCreate<UIProperty::Type::mesh_asset_type>("mesh",
                                                              stash.mMeshGuid);
    properties.getOrCreate<UIProperty::Type::material_asset_type>(
      "material", stash.mMaterialGuid);
    file << properties.toJSON();
}