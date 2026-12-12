#ifndef ASSET_MANAGER_HPP
#define ASSET_MANAGER_HPP

#include "asset.hpp"
#include "material.hpp"
#include "mesh.hpp"
#include "model.hpp"
#include "shadedmesh.hpp"
#include "texture2d.hpp"
#include "typehelpers.hpp"
#include "uniqueref.hpp"
#include <array>
#include <filesystem>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class AssetManager {
public:
    enum class Type : size_t {
        texture,
        mesh,
        material,
        shaded_mesh,
        model,
        max
    };

    // Type mappings
    template <size_t type>
    struct AssetTypeMapper;

    template <>
    struct AssetTypeMapper<(size_t)Type::texture> {
        using type = Texture2D;
    };

    template <>
    struct AssetTypeMapper<(size_t)Type::mesh> {
        using type = Mesh;
    };

    template <>
    struct AssetTypeMapper<(size_t)Type::material> {
        using type = Material;
    };

    template <>
    struct AssetTypeMapper<(size_t)Type::shaded_mesh> {
        using type = ShadedMesh;
    };

    template <>
    struct AssetTypeMapper<(size_t)Type::model> {
        using type = Model;
    };

public:
    template <Type AssetType>
    Asset<typename AssetTypeMapper<(size_t)AssetType>::type>&
    getAsset(const xg::Guid& guid) const {
        auto&       map{ std::get<(size_t)AssetType>(mAssets) };
        const auto& foundAsset{ map.find(guid) };
        if (foundAsset != map.end()) {
            return foundAsset->second;
        }
        return std::get<(size_t)AssetType>(mMissingAssets);
    }

    // void renderTextureSelector(xg::Guid* outGuid, void* uiState);
    void loadFromDirectory(const std::filesystem::path& directory);

private:
    template <size_t N>
    void
    tryLoadDirectoryItemAsAsset(const std::filesystem::directory_entry& item,
                                const std::filesystem::path& extension) {
        // Check extension
        if (std::get<N>(sFileExtensions).count(extension)) {
            using SpecificAsset = Asset<typename AssetTypeMapper<N>::type>;

            std::optional<SpecificAsset> asset
              = SpecificAsset::fromFile(item.path(), *this);

            if (asset) {
                std::unique_ptr<SpecificAsset> assetPtr{
                    std::make_unique<SpecificAsset>(std::move(*asset))
                };
                xg::Guid guid{ assetPtr->getGuid() };
                auto&    map{ std::get<N>(mAssets) };
                map.emplace(std::move(guid), std::move(assetPtr));
            } else {
                std::cerr << "Asset " << item.path()
                          << " has no meta file. You must import this asset to "
                             "use it\n";
            }
        }
    }

    template <size_t... Is>
    void tryLoadDirectoryItemAsAllAssets(
      const std::filesystem::directory_entry& item,
      const std::filesystem::path& extension, std::index_sequence<Is...>) {
        (tryLoadDirectoryItemAsAsset<Is>(item, extension), ...);
    }

private: // Types
    // Container types
    template <Assetable AssetT>
    using GuidAssetMap = std::unordered_map<xg::Guid, UniqueRef<Asset<AssetT>>>;

    template <Assetable AssetT>
    using AssetSharedRef = SharedRef<AssetT>;

    // Sequence types
    using GuidAssetMaps
      = TupleOfMappedContainers_t<AssetTypeMapper, GuidAssetMap,
                                  (size_t)Type::max>;

    using AssetSharedRefs
      = TupleOfMappedContainers_t<AssetTypeMapper, AssetSharedRef,
                                  (size_t)Type::max>;

    using AssetFilePaths
      = RepeatTypeTuple_t<std::unordered_set<std::filesystem::path>,
                          (size_t)Type::max>;

private: // Members
    /*

        texture,
        mesh,
        material,
        shaded_mesh,
        max
    */
    GuidAssetMaps mAssets;

    SharedRef<Texture2D>  mMissingTexture{ std::make_shared<Texture2D>(
      "assets/images/missing.png") };
    SharedRef<Material>   mMissingMaterial{ std::make_shared<Material>(
      Material::createFromDataProperties(
        std::array<const std::reference_wrapper<const Texture2D>,
                     TextureTypes::max>{ mMissingTexture, mMissingTexture,
                                         mMissingTexture })) };
    SharedRef<Mesh>       mMissingMesh{ std::make_shared<Mesh>(
      "assets/meshes/missing.mesh") };
    SharedRef<ShadedMesh> mMissingShadedMesh{ std::make_shared<ShadedMesh>(
      mMissingMesh, mMissingMaterial) };

    AssetSharedRefs mMissingAssets{ mMissingTexture, mMissingMesh,
                                    mMissingMaterial, mMissingShadedMesh };

    static inline const AssetFilePaths sFileExtensions{
        { ".png", ".jpg", ".jpeg", ".tga" },
        { ".mesh" },
        { ".material" },
        { ".shaded_mesh" }
    };
};

#endif