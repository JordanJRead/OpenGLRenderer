#include "Move3.hpp"

#include "sceneobject.hpp"
#include "glm/glm.hpp"
#include <chrono>
#include <iostream>

Move3::Move3(EditableProperties& properties) {
    mSpeed = properties.getOrCreate<EditableProperty::Type::double_type>("Speed");
    mIsUp = properties.getOrCreate<EditableProperty::Type::bool_type>("Up");
}

void Move3::update(float deltaTime, SceneObject& sceneObject) {
    if (mIsUp)
        sceneObject.getTransform().mPosition.z += mSpeed * deltaTime;
    else
        sceneObject.getTransform().mPosition.x += mSpeed * deltaTime;
}
