#ifndef SCRIPT_HPP
#define SCRIPT_HPP

#include "component.hpp"
#include "nlohmann/json.hpp"
#include <string_view>

class SceneObject;

class Script {
public:
    virtual void update(float deltaTime, SceneObject& sceneObject) = 0;
};

#endif