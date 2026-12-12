#include "modelrenderer.hpp"
#include "assetmanager.hpp"

ModelRenderer::ModelRenderer(const JSON& json)
: Component{ "ModelRenderer", json, false } {
    readOwnProperties();
}

void ModelRenderer::readProperties(UIProperties&       properties,
                                   const AssetManager& assetManager) {
    xg::Guid guid{ properties.getOrCreate<UIProperty::Type::model_asset_type>(
      "Model") };
    mModel = assetManager.getAsset<AssetManager::Type::model>(guid).mData;
}