#include "assetmanager.hpp"
#include "imgui/imgui.h"
#include <functional>
#include <iostream>
#include <memory>

// void AssetManager::renderTextureSelector(xg::Guid* outGuid, void* uiState) {
//     const Texture2D& texture{ getTexture(*outGuid) };
//     std::string      fileName{ texture.getFilePath().stem().string() };
//     ImGuiID          id      = ImGui::GetID(uiState);
//     ImGuiStorage*    storage = ImGui::GetStateStorage();
//     if (!storage) {
//         std::cerr << "ERROR: AssetManager::renderTextureSelector: ImGui "
//                      "storage object is nullptr!\n";
//         return;
//     }
//     bool isOpen{ storage->GetBoolRef(id, false) };
//     ImGui::LabelText(outGuid->str().c_str(), "");
//     if (isOpen) {
//         // TODO popup with all loaded textures, scrolling, search bar
//     }
// }

void AssetManager::loadFromDirectory(const std::filesystem::path& directory) {
    for (const auto& item : std::filesystem::directory_iterator{ directory }) {
        if (item.path().has_extension()) {
            const auto& extension{ item.path().extension() };
            tryLoadDirectoryItemAsAllAssets(
              item, extension,
              std::make_index_sequence<(size_t)AssetManager::Type::max>{});

        } else if (item.is_directory()
                   && item.path().stem().string()[0] != '.') {
            loadFromDirectory(item.path());
        }
    }
}