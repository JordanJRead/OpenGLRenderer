#ifndef UI_PROPERTY_H
#define UI_PROPERTY_H

#include "crossguid/guid.hpp"
#include "glm/glm.hpp"
#include "nlohmann/json.hpp"
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

class UIProperty {
public:
    using Variant
      = std::variant<bool, glm::vec3, glm::vec3, double, int, std::string,
                     glm::vec3, glm::vec4, std::vector<UIProperty>, xg::Guid,
                     xg::Guid, xg::Guid, xg::Guid, xg::Guid>;

    enum class Type {
        bool_type,
        colour_type,
        direction_type,
        double_type,
        int_type,
        string_type,
        vec3_type,
        vec4_type,
        list_type,
        texture_asset_type,
        mesh_asset_type,
        material_asset_type,
        shaded_mesh_asset_type,
        model_asset_type,
        max
    };

    template <Type TypeEnum>
    using UnderlyingType
      = std::variant_alternative_t<(size_t)TypeEnum, Variant>;

    static_assert((size_t)(Type::max)
                  == std::variant_size_v<UIProperty::Variant>);

    template <Type type>
    struct TypeTag {};

    template <Type TypeEnum>
    void initialize(const UnderlyingType<TypeEnum>& value, TypeTag<TypeEnum>) {
        mValue.emplace<(size_t)TypeEnum>(value);
    }

    template <Type TypeEnum>
    void initialize(UnderlyingType<TypeEnum>&& value, TypeTag<TypeEnum>) {
        mValue.emplace<(size_t)TypeEnum>(std::move(value));
    }

    UIProperty(const JSON& json);

    JSON toJSON() const;

    Type getType() const;

    template <Type TypeEnum>
    UnderlyingType<TypeEnum>& get() {
        return std::get<static_cast<size_t>(TypeEnum)>(mValue);
    }

    template <Type TypeEnum>
    const UnderlyingType<TypeEnum>& get() const {
        return std::get<static_cast<size_t>(TypeEnum)>(mValue);
    }

private:
    UIProperty::Variant mValue;
};

#endif
