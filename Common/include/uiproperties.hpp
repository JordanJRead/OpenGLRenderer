#ifndef CONSTRUCTABLE_PROPERTIES
#define CONSTRUCTABLE_PROPERTIES

#include "nlohmann/json.hpp"
#include "uiproperty.hpp"
#include <map>
#include <string>
#include <string_view>
#include <vector>

class AssetManager;

class UIProperties {
public:
    UIProperties(const JSON& json);
    UIProperties() = default;
    JSON toJSON() const;

    template <UIProperty::Type TypeEnum>
    UIProperty::UnderlyingType<TypeEnum>&
    getOrCreate(const std::string&                          propertyName,
                const UIProperty::UnderlyingType<TypeEnum>& defaultValue) {
        return getOrCreateInternal<TypeEnum>(propertyName, &defaultValue);
    }

    template <UIProperty::Type TypeEnum>
    UIProperty::UnderlyingType<TypeEnum>&
    getOrCreate(const std::string& propertyName) {
        return getOrCreateInternal<TypeEnum>(propertyName, nullptr);
    }

    void renderUI(const AssetManager& assetManager);

    void removeUnused();

private:
    template <typename T, UIProperty::Type TypeEnum>
    void add(const std::string& propertyName, const T& value,
             UIProperty::TypeTag<TypeEnum> typeTag) {
        mProperties.insert({
          propertyName, UIProperty{ value, typeTag }
        });
    }

    template <UIProperty::Type TypeEnum>
    UIProperty::UnderlyingType<TypeEnum>&
    getOrCreateInternal(const std::string& propertyName,
                        const UIProperty::UnderlyingType<TypeEnum>* defaultValue
                        = nullptr) {
        mAccessedProperties.push_back(propertyName);
        if (!mProperties.contains(propertyName)) {
            add(propertyName,
                defaultValue ? *defaultValue
                             : UIProperty::UnderlyingType<TypeEnum>{},
                UIProperty::TypeTag<TypeEnum>{});
        }
        return mProperties.at(propertyName).get<TypeEnum>();
    }

    std::map<std::string, UIProperty> mProperties;
    std::vector<std::string>          mAccessedProperties;
};

#endif