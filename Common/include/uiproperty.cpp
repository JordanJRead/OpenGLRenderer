#include "uiproperty.hpp"

#include "jsonhelpers.hpp"
#include <cassert>

UIProperty::Type UIProperty::getType() const {
    return (Type)(mValue.index());
}

UIProperty::UIProperty(const JSON& json) {
    assert(json.is_object());
    assert(json.at("type").is_number_integer());

    UIProperty::Type type{ json.at("type") };
    JSON             valueJSON = json.at("value");
    switch (type) {
    case UIProperty::Type::bool_type:
        initialize(valueJSON.m_data.m_value.boolean,
                   TypeTag<Type::bool_type>{});
        break;

    case UIProperty::Type::colour_type:
        initialize(JSONHelpers::toVec3(valueJSON),
                   TypeTag<Type::colour_type>{});
        break;

    case UIProperty::Type::direction_type:
        initialize(JSONHelpers::toVec3(valueJSON),
                   TypeTag<Type::direction_type>{});
        break;

    case UIProperty::Type::double_type:
        initialize(valueJSON.m_data.m_value.number_float,
                   TypeTag<Type::double_type>{});
        break;

    case UIProperty::Type::int_type:
        initialize((int)valueJSON.m_data.m_value.number_integer,
                   TypeTag<Type::int_type>{});
        break;

    case UIProperty::Type::string_type:
        initialize(*valueJSON.m_data.m_value.string,
                   TypeTag<Type::string_type>{});
        break;

    case UIProperty::Type::vec3_type:
        initialize(JSONHelpers::toVec3(valueJSON), TypeTag<Type::vec3_type>{});
        break;

    case UIProperty::Type::vec4_type:
        initialize(JSONHelpers::toVec4(valueJSON), TypeTag<Type::vec4_type>{});
        break;

    case UIProperty::Type::list_type:

    {
        assert(valueJSON.is_array());
        std::vector<JSON>       innerJSONs{ valueJSON };
        std::vector<UIProperty> properties;

        for (const JSON& innerJSON : innerJSONs) {
            properties.emplace_back(innerJSON);
        }

        initialize(std::move(properties), TypeTag<Type::list_type>{});
    }

    break;

    case UIProperty::Type::texture_asset_type:
        initialize(xg::Guid{ std::string{ valueJSON } },
                   TypeTag<Type::texture_asset_type>{});
        break;

    case UIProperty::Type::mesh_asset_type:
        initialize(xg::Guid{ std::string{ valueJSON } },
                   TypeTag<Type::mesh_asset_type>{});
        break;

    case UIProperty::Type::material_asset_type:
        initialize(xg::Guid{ std::string{ valueJSON } },
                   TypeTag<Type::material_asset_type>{});
        break;
    }
}

JSON UIProperty::toJSON() const {
    JSON json;
    json["type"] = getType();

    switch (getType()) {
    case UIProperty::Type::bool_type:
        json["value"] = get<UIProperty::Type::bool_type>();
        break;

    case UIProperty::Type::colour_type:
        json["value"]
          = JSONHelpers::fromVec3(get<UIProperty::Type::colour_type>());
        break;

    case UIProperty::Type::direction_type:
        json["value"]
          = JSONHelpers::fromVec3(get<UIProperty::Type::direction_type>());
        break;

    case UIProperty::Type::double_type:
        json["value"] = get<UIProperty::Type::double_type>();
        break;

    case UIProperty::Type::int_type:
        json["value"] = get<UIProperty::Type::int_type>();
        break;

    case UIProperty::Type::string_type:
        json["value"] = get<UIProperty::Type::string_type>();
        break;

    case UIProperty::Type::vec3_type:
        json["value"]
          = JSONHelpers::fromVec3(get<UIProperty::Type::vec3_type>());
        break;

    case UIProperty::Type::vec4_type:
        json["value"]
          = JSONHelpers::fromVec4(get<UIProperty::Type::vec4_type>());
        break;

    case UIProperty::Type::list_type:
        json["value"] = JSON::array();
        for (const UIProperty& property : get<UIProperty::Type::list_type>()) {
            json["value"].push_back(property.toJSON());
        }
        break;

    case UIProperty::Type::texture_asset_type:
        json["value"] = get<UIProperty::Type::texture_asset_type>().str();
        break;

    case UIProperty::Type::mesh_asset_type:
        json["value"] = get<UIProperty::Type::mesh_asset_type>().str();
        break;

    case UIProperty::Type::material_asset_type:
        json["value"] = get<UIProperty::Type::material_asset_type>().str();
        break;
    }
}