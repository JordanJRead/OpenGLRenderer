#include "component.hpp"
#include "assetmanager.hpp"
#include "imgui/imgui.h"

Component::Component(std::string_view componentName, const JSON& json,
                     bool isScript)
: mComponentName{ componentName }
, mIsScript{ isScript }
, UIPropertyBased{ json } {
}

std::string_view Component::getName() const {
    return mComponentName;
}

void Component::renderUIProperties(const AssetManager& assetManager) {
    ImGui::SeparatorText(mComponentName.c_str());
    UIPropertyBased::renderUIProperties(assetManager);
}

bool Component::isScript() const {
    return mIsScript;
}

Component::~Component() {
}
