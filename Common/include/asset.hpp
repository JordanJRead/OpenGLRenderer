#ifndef ASSET_HPP
#define ASSET_HPP

#include "assetmetadata.hpp"
#include "crossguid/guid.hpp"
#include "nlohmann/json.hpp"
#include "sharedref.hpp"
#include "uiproperties.hpp"
#include "uipropertybased.hpp"
#include <filesystem>
#include <fstream>
#include <optional>
#include <type_traits>
#include <utility>

class AssetManager;

template <typename T>
concept HasAssetStash = requires() { typename T::AssetStash; };

template <typename T>
concept AssetLoadable
  = (HasAssetStash<T> && requires(const std::filesystem::path& path, UIProperties& metaProperties, const AssetManager& assetManager) {
        {
            T::fromAssetFile(path, metaProperties, assetManager)
        } -> std::same_as<std::pair<T, typename T::AssetStash>>;
    }) || (!HasAssetStash<T> && requires(const std::filesystem::path& path, UIProperties& metaProperties, const AssetManager& assetManager) {
        {
            T::fromAssetFile(path, metaProperties, assetManager)
        } -> std::same_as<T>;
    });

template <typename T>
concept CanReadProperties
  = (HasAssetStash<T> && requires(T instance, UIProperties& properties, const AssetManager& assetManager) {
        {
            instance.updateFromProperties(properties, assetManager)
        } -> std::same_as<typename T::AssetStash>;
    }) || (!HasAssetStash<T> && requires(T instance, UIProperties& properties, const AssetManager& assetManager) {
        {
            instance.updateFromProperties(properties, assetManager)
        } -> std::same_as<void>;
    });

template <typename T>
concept AssetSaveable
  = (HasAssetStash<T> && requires(T instance, const std::filesystem::path& path, T::AssetStash stash) {
        {
            instance.assetSaveToMetadata(path, stash)
        } -> std::same_as<UIProperties>;
    }) || (!HasAssetStash<T> && requires(T instance, const std::filesystem::path& path) {
        { instance.assetSaveToMetadata(path) } -> std::same_as<UIProperties>;
    });

template <typename T>
concept Assetable = AssetLoadable<T> && AssetSaveable<T>;

struct EmptyStructWithReadProperties {
    EmptyStructWithReadProperties() {
    }
    EmptyStructWithReadProperties(const JSON&) {
    }
    virtual void readProperties(UIProperties& properties) = 0;
};

struct EmptyStruct {};

template <typename T>
struct AssetStashOrEmpty {
    using type = EmptyStruct;
};

template <HasAssetStash T>
struct AssetStashOrEmpty<T> {
    using type = T::AssetStash;
};

template <Assetable T>
class Asset : public std::conditional_t<CanReadProperties<T>, UIPropertyBased,
                                        EmptyStructWithReadProperties> {
public:
    Asset(Asset&&)            = default;
    Asset& operator=(Asset&&) = default;

    static std::optional<Asset>
    fromFile(const std::filesystem::path& dataFilePath,
             const AssetManager&          assetManager) {
        // TODO make cleaner
        std::optional<AssetMetadata> metadata{ AssetMetadata::fromFile(
          AssetMetadata::dataPathToMetadataPath(dataFilePath)) };

        if (!metadata) {
            return std::nullopt;
        }

        if constexpr (HasAssetStash<T>) {
            std::pair<T, T::AssetStash> data{ T::fromAssetFile(
              dataFilePath, (*metadata).mUIProperties, assetManager) };
            typename T::AssetStash      stash{ std::move(data.second) };

            return Asset{ std::make_shared<T>(std::move(data.first)),
                          dataFilePath, std::move(*metadata), assetManager,
                          std::move(stash) };
        } else {
            // No stash, construct shared by forwarding args and create
            SharedRef<T> data{ std::make_shared<T>(T::fromAssetFile(
              dataFilePath, (*metadata).mUIProperties, assetManager)) };

            return Asset{
                data, dataFilePath, std::move(*metadata), assetManager, {}
            };
        }
    }

    void readProperties(UIProperties& properties) override {
        if constexpr (CanReadProperties<T>) {
            if constexpr (HasAssetStash<T>) {
                mStash = mData->updateFromProperties(properties, mAssetManager);
            } else {
                mData->updateFromProperties(properties, mAssetManager);
            }
        }
    }

    const xg::Guid& getGuid() const {
        return mMetadata.getGuid();
    }

    void save() {
        mMetadata.saveToFile();
    }

private:
    Asset(SharedRef<T> data, const std::filesystem::path& path,
          AssetMetadata&& metadata, const AssetManager& assetManager,
          AssetStashOrEmpty<T>::type&& stash)
    : mData{ data }
    , mPath{ path }
    , mMetadata{ metadata }
    , std::conditional_t<CanReadProperties<T>, UIPropertyBased,
                         EmptyStructWithReadProperties>{ JSON::object() }
    , mAssetManager{ assetManager }
    , mStash{ std::move(stash) } {
        if constexpr (CanReadProperties<T>) {
            this->readOwnProperties();
        }
    }

public:
    SharedRef<T> mData;

private:
    std::filesystem::path      mPath;
    AssetMetadata              mMetadata;
    AssetStashOrEmpty<T>::type mStash;
    const AssetManager&        mAssetManager;
};

#endif