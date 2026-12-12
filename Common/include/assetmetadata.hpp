#ifndef ASSET_METADATA
#define ASSET_METADATA

#include "crossguid/guid.hpp"
#include "uiproperties.hpp"
#include <filesystem>
#include <optional>

class AssetMetadata {
public:
    static std::optional<AssetMetadata>
         fromFile(const std::filesystem::path& metadataFilePath);
    void saveToFile() const;
    void saveToFile(const std::filesystem::path& targetMetadataFilePath) const;
    JSON toJSON() const;

    static std::filesystem::path
    dataPathToMetadataPath(const std::filesystem::path& dataFilePath);
    const xg::Guid& getGuid() const;

public:
    UIProperties mUIProperties;

private:
    xg::Guid              mGuid;
    std::filesystem::path mPath;

private:
    AssetMetadata(const xg::Guid& guid, const JSON& propertyJSON,
                  const std::filesystem::path path);
};

#endif