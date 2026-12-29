#ifndef SCENE_OBJECT_COMPONENT_H
#define SCENE_OBJECT_COMPONENT_H

#include "componenti.hpp"
#include "editableproperties.hpp"
#include "imgui/imgui.h"
#include "typename.hpp"
#include <nlohmann/json.hpp>
#include <string>
#include <string_view>
#include <type_traits>

class Script;

template <typename T>
concept Componentable = std::constructible_from<T, EditableProperties&>;

template <Componentable T>
class Component : public ComponentI {
public:
    Component(const EditableProperties& properties)
    : mUIProperties{ properties }, mData{ mUIProperties } {
        mName = TypeName::getTypeName<T>();
    }

    void renderUIProperties() override {
        ImGui::SeparatorText(mName.c_str());
        mUIProperties.renderUI();
        ImGui::PushID(this);
        if (ImGui::Button("Update")) {
            ImGui::PopID();
            mData = T{ mUIProperties };
        } else {
            ImGui::PopID();
        }
    }

    JSON toJSON() const override {
        return mUIProperties.toJSON();
    }

    std::string getName() const override {
        return mName;
    }

    Script* asScript() override {
        if constexpr (std::is_base_of_v<Script, T>) {
            return static_cast<Script*>(&mData);
        } else {
            return nullptr;
        }
    }

    const EditableProperties& getProperties() const override {
        return mUIProperties;
    }

public:
    EditableProperties mUIProperties;
    T                  mData;

private:
    std::string mName;

private:
    Component(void* data);
};

#endif