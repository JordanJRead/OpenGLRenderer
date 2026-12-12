#include "assetmetadata.hpp"
#include <fstream>

std::optional<AssetMetadata>
AssetMetadata::fromFile(const std::filesystem::path& metadataFilePath) {
    std::ifstream file{ metadataFilePath };

    if (!file.is_open()) {
        return std::nullopt;
        // Create new metadata file
        AssetMetadata newMetadata{ xg::newGuid(), JSON::object(),
                                   metadataFilePath };

        std::ofstream outNewFile{ metadataFilePath };
        outNewFile << std::setw(1) << newMetadata.toJSON();
        outNewFile.close();

        return newMetadata;
    }

    JSON json = JSON::parse(file);
    return AssetMetadata{ xg::Guid{ json.at("guid").get<std::string>() },
                          json.at("options"), metadataFilePath };
}

AssetMetadata::AssetMetadata(const xg::Guid& guid, const JSON& propertyJSON,
                             const std::filesystem::path path)
: mUIProperties{ propertyJSON }, mGuid{ guid }, mPath{ path } {
}

void AssetMetadata::saveToFile() const {
    saveToFile(mPath);
}

JSON AssetMetadata::toJSON() const {
    JSON json;
    json["guid"]    = mGuid.str();
    json["options"] = mUIProperties.toJSON();
    return json;
}

void AssetMetadata::saveToFile(
  const std::filesystem::path& targetMetadataFilePath) const {
    std::ofstream file{ targetMetadataFilePath };
    file << std::setw(1) << toJSON();
}

std::filesystem::path AssetMetadata::dataPathToMetadataPath(
  const std::filesystem::path& dataFilePath) {
    std::filesystem::path metaPath{ dataFilePath };
    std::string           newFileName{ "." };
    newFileName += dataFilePath.stem().string();
    newFileName += ".meta";
    metaPath.replace_filename(newFileName);
    return metaPath;
}

const xg::Guid& AssetMetadata::getGuid() const {
    return mGuid;
}
