#ifndef COMPONENT_I_HPP
#define COMPONENT_I_HPP

#include "nlohmann/json.hpp"
#include <string_view>

class UIProperties;
class Script;

class ComponentI {
public:
    virtual void                      renderUIProperties()  = 0;
    virtual JSON                      toJSON() const        = 0;
    virtual std::string               getName() const       = 0;
    virtual Script*                   asScript()            = 0;
    virtual const UIProperties& getProperties() const = 0;

    virtual ~ComponentI() = default;
};

#endif