#ifndef modelolditslikeanimporter_H
#define modelolditslikeanimporter_H

#include "component.hpp"
#include "glad/glad.h"
#include "mesholditsashadedmesh.hpp"
#include <memory>
#include <nlohmann/json.hpp>
#include <span>
#include <string_view>
#include <vector>

struct aiMesh;
struct aiNode;
struct aiScene;
class Mesh;
namespace TextureTypes {
    enum Type;
}

class modelolditslikeanimporter : public Component {
    friend class MeshOldItsAShadedMesh;

public:
    modelolditslikeanimporter(const JSON& json = JSON::object());
    const std::vector<Mesh>& getMeshes() const {
        return mMeshes;
    }
    const std::span<const Mesh> getMeshes();
    bool                        isValid() const {
        return mIsValid;
    }

private:
    std::vector<MeshOldItsAShadedMesh>      mMeshes;
    std::vector<Texture2D> mTextures;
    std::string            mDirectory;
    std::string            mObjPath;
    bool                   mIsValid;

    void             processNode(aiNode* mesh, const aiScene* scene);
    void             processMesh(aiMesh* mesh, const aiScene* scene);
    size_t           addTexture(std::string_view imagePath);
    const Texture2D& getTexture(size_t             index,
                                TextureTypes::Type textureType) const;

    void readProperties(UIProperties& properties) override;
};

#endif