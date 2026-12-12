#ifndef MODEL_RENDERER_HPP
#define MODEL_RENDERER_HPP

#include "component.hpp"
#include "model.hpp"
#include "sharedref.hpp"

class ModelRenderer : public Component {
public:
    ModelRenderer(const JSON& json);
    SharedRef<Model> mModel;

private:
    void readProperties(UIProperties&       properties,
                        const AssetManager& assetManager) override;
};

#endif