#ifndef SCENE_OBJECT_H
#define SCENE_OBJECT_H

#include "component.hpp"
#include "componentmanager.hpp"
#include "script.hpp"
#include "transform.hpp"
#include "uniqueref.hpp"
#include "viewing.hpp"
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

class SceneObject {
public:
    SceneObject(const Transform& transform, std::string_view name,
                SceneObject* parent);
    void addChild(const Transform& transform, std::string_view name);
    SceneObject(const JSON& json, SceneObject* parent);
    void addChild(const JSON& json);

    JSON toJSON() const;

    void destroyChild(SceneObject& child);
    void reloadScripts();

    const Transform& getTransform() const;
    Transform&       getTransform();
    std::string_view getName() const {
        return mName;
    }
    std::string& getName() {
        return mName;
    }
    SceneObject* getParent() const {
        return mParent;
    }
    std::vector<UniqueRef<SceneObject>>& getChildren() {
        return mChildren;
    }
    const std::vector<UniqueRef<SceneObject>>& getChildren() const {
        return mChildren;
    }
    std::vector<UniqueRef<ComponentI>>& getComponents() {
        return mComponents;
    }
    const std::vector<UniqueRef<ComponentI>>& getComponents() const {
        return mComponents;
    }
    bool addComponentFromName(std::string_view componentTypeName);

    template <Componentable ComponentType>
    bool addComponent() {
        if (getComponent<ComponentType>()) {
            return false;
        }
        mComponents.emplace_back(
          ComponentManager::instance().createComponent<ComponentType>(
            EditableProperties{}));
        return true;
    }

    SceneObject(const SceneObject&) = delete;

    template <Componentable T>
    T* getComponent() {
        std::string typeName{ TypeName::getTypeName<T>() };

        for (auto& component : mComponents) {
            if (component->getName() == typeName) {
                Component<T>& real{ static_cast<Component<T>&>(*component) };
                return &(real.mData);
            }
        }
        return nullptr;
    }

    template <Componentable T>
    const T* getComponent() const {
        std::string typeName{ TypeName::getTypeName<T>() };

        for (const auto& component : mComponents) {
            if (component->getName() == typeName) {
                const Component<T>& real{ static_cast<const Component<T>&>(
                  *component) };
                return &(real.mData);
            }
        }
        return nullptr;
    }

    Viewable<SceneObject> mViewable{ this };

private:
    std::vector<UniqueRef<ComponentI>>  mComponents;
    std::vector<UniqueRef<SceneObject>> mChildren;
    SceneObject*                        mParent;
    Transform                           mTransform;
    std::string                         mName;
};

#endif