#ifndef UI_PROPERTY_BASED
#define UI_PROPERTY_BASED

#include "uiproperties.hpp"

class AssetManager;

class UIPropertyBased {
public:
    UIPropertyBased(const JSON& propertyJSON);
    void         readOwnProperties();
    virtual void renderUIProperties(const AssetManager& assetManager);
    JSON         toJSON() const;

private:
    UIProperties mUIProperties;
    virtual void readProperties(UIProperties&       properties,
                                const AssetManager& assetManager)
      = 0;
};

#endif