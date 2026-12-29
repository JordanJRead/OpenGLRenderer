#ifndef POINT_LIGHT_H
#define POINT_LIGHT_H

#include "component.hpp"
#include "glm/glm.hpp"
#include "nlohmann/json.hpp"

class PointLight {
public:
    PointLight(EditableProperties& properties);
    glm::vec3 mColour;
};

#endif