#include "pointlight.hpp"
#include "jsonhelpers.hpp"
#include <array>
#include <stdexcept>

PointLight::PointLight(UIProperties& properties) {
    mColour
      = properties.getOrCreate<UIProperty::Type::colour_type>("colour");
}