#include "uiproperties.hpp"

#include "assetmanager.hpp"
#include "imgui.h"
#include "imgui_stdlib.h"
#include "jsonhelpers.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>

using Type = UIProperty::Type;

template <Type TypeEnum>
using TypeTag = UIProperty::TypeTag<TypeEnum>;

UIProperties::UIProperties(const JSON& json) {
    mProperties.clear();
    mAccessedProperties.clear();
    if (json.type() != JSON::value_t::object) {
        throw std::runtime_error("UIPROPERTIES::UIPROPERTIES "
                                 "ERROR: json must be object type");
    }

    // data has 'type' and 'value'
    for (auto& [propertyName, data] : json.items()) {
        mProperties.try_emplace(propertyName, data);
    }
}

JSON UIProperties::toJSON() const {
    JSON json = JSON::object();

    for (const auto& [name, property] : mProperties) {
        json[name] = property.toJSON();
    }

    return json;
}

void UIProperties::removeUnused() {
    for (auto it = mProperties.begin(); it != mProperties.end();) {
        if (std::find(mAccessedProperties.begin(), mAccessedProperties.end(),
                      it->first)
            == mAccessedProperties.end()) {
            it = mProperties.erase(it);
        } else {
            ++it;
        }
    }
    mAccessedProperties.clear();
}

void UIProperties::renderUI(const AssetManager& assetManager) {
    ImGui::PushID(this);
    typedef UIProperty::Type Type;
    for (auto& pair : mProperties) {

#error
        // TODO move to property.renderUI
        // should it be passed a name then?
        switch (pair.second.getType()) {
        case Type::bool_type:
            ImGui::Checkbox(pair.first.data(),
                            &pair.second.get<Type::bool_type>());
            break;

        case Type::colour_type:
            ImGui::ColorEdit3(pair.first.data(),
                              (float*)&pair.second.get<Type::colour_type>());
            break;

        case Type::direction_type:
            ImGui::DragFloat3(pair.first.data(),
                              (float*)&pair.second.get<Type::direction_type>());
            if (glm::length(pair.second.get<Type::direction_type>()) != 0)
                pair.second.get<Type::direction_type>()
                  = glm::normalize(pair.second.get<Type::direction_type>());
            break;

        case Type::double_type:
            ImGui::DragScalar(pair.first.data(), ImGuiDataType_Double,
                              &pair.second.get<Type::double_type>());
            break;

        case Type::int_type:
            ImGui::DragInt(pair.first.data(),
                           &pair.second.get<Type::int_type>());
            break;

        case Type::string_type:
            ImGui::InputText(pair.first.data(),
                             &pair.second.get<Type::string_type>());
            break;

        case Type::vec3_type:
            ImGui::DragFloat3(pair.first.data(),
                              (float*)&pair.second.get<Type::vec3_type>());
            break;

        case Type::vec4_type:
            ImGui::DragFloat4(pair.first.data(),
                              (float*)&pair.second.get<Type::vec4_type>());
            break;

        case Type::texture_asset_type:
            ImGui::LabelText(pair.first.data(), "");
            ImGui::SameLine();
            assetManager.renderAssetSelector<AssetManager::Type::texture>(
              &pair.second.get<Type::texture_asset_type>(), this);
        }
    }
    ImGui::PopID();
}