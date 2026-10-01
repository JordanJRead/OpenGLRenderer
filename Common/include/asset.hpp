#ifndef ASSET_HPP
#define ASSET_HPP

#include "assetmetadata.hpp"
#include "nlohmann/json.hpp"
#include "uiproperties.hpp"
#include <filesystem>
#include <fstream>
#include <optional>
#include <type_traits>

template <typename T>
concept UsesPropertyDrivenAssetData
  = requires(T instance, UIProperties& properties) {
        { T::fromAssetProperties(properties, properties) } -> std::same_as<T>;
        {
            instance.updateFromNewAssetProperties(properties, properties)
        } -> std::same_as<void>;
        { instance.getDataPropertiesToSave() } -> std::same_as<UIProperties>;
    };

template <typename T>
concept UsesImmutableAssetData = requires(T instance, UIProperties& properties,
                                          const std::filesystem::path& path) {
    { T::fromAssetFile(path, properties) } -> std::same_as<T>;
    { instance.updateFromNewAssetProperties(properties) } -> std::same_as<void>;
};

template <typename T>
concept Assetable = UsesPropertyDrivenAssetData<T> || UsesImmutableAssetData<T>;

template <Assetable T>
class Asset {
public:
    static Asset fromFile(const std::filesystem::path& dataFilePath) {
        AssetMetadata metadata{ AssetMetadata::fromFile(
          AssetMetadata::dataPathToMetadataPath(dataFilePath)) };

        if constexpr (UsesPropertyDrivenAssetData<T>) {
            std::ifstream dataFile{ dataFilePath };
            UIProperties  dataProperties{ JSON::parse(dataFile) };
            T             data{ T::fromAssetProperties(dataProperties,
                                                       metadata.mUIProperties) };
            return Asset{ std::move(metadata), std::move(dataProperties),
                          std::move(data), dataFilePath };
        }

        else if constexpr (UsesImmutableAssetData<T>) {
            T data{ T::fromAssetFile(dataFilePath, metadata.mUIProperties) };
            return Asset{ std::move(metadata), std::move(data), dataFilePath };
        }
    }

    /*
    void renderProperties() {
        if constexpr (UsesPropertyDrivesAssetData<T>) {
            mDataProperties.render();
            mMetadata.mUIProperties.render();
            if (ImGui::Button("Update"))
                mData.updateFromNewASsetProperties(mDataProperties,
    mMetadata.mUIProperties);
        }
        else if constexpr (UsesImmutableAssetData<T>) {
            mMetadata.mUIProperties.render();
            if (ImGui::Button("Update"))
                mData.updateFromNewASsetProperties(mMetadata.mUIProperties);
        }
    }
    */

    ~Asset() noexcept {
        if constexpr (UsesPropertyDrivenAssetData<T>) {
            UIProperties savedDataProperties{ mData.getDataPropertiesToSave() };
            std::ofstream file{ mPath };
            file << std::setw(1) << savedDataProperties.toJSON();
        }
        mMetadata.saveToFile();
    }

    Asset(Asset&&) = default;

    const T& getData() const {
        return mData;
    }

    const xg::Guid& getGuid() const {
        return mMetadata.getGuid();
    }

private:
    Asset(AssetMetadata&& metadata, UIProperties&& dataProperties, T&& data,
          const std::filesystem::path& path)
    requires UsesPropertyDrivenAssetData<T>
    : mMetadata{ std::move(metadata) }
    , mDataProperties{ std::move(dataProperties) }
    , mData{ std::move(data) }
    , mPath{ std::move(path) } {
    }

    Asset(AssetMetadata&& metadata, T&& data, const std::filesystem::path& path)
    requires UsesImmutableAssetData<T>
    : mMetadata{ std::move(metadata) }
    , mData{ std::move(data) }
    , mPath{ std::move(path) } {
    }

private:
    // For std::conditional_t below
    struct Nothing {};

private:
    AssetMetadata mMetadata;

    // Only property driven assets should have properties
    [[no_unique_address]] std::conditional_t<
      UsesPropertyDrivenAssetData<T>, UIProperties, Nothing> mDataProperties;
    T                                                        mData;
    std::filesystem::path                                    mPath;
};

#endif