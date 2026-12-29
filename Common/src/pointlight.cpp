#include "pointlight.hpp"
#include "jsonhelpers.hpp"
#include <array>
#include <stdexcept>

PointLight::PointLight(EditableProperties& properties) {
    mColour
      = properties.getOrCreate<EditableProperty::Type::colour_type>("colour");
}