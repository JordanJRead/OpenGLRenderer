#ifndef COMPONENT_MANAGER_H
#define COMPONENT_MANAGER_H
#include "boost/pfr/pfr.hpp"
#include "component.hpp"
#include <Windows.h>
#include <atomic>
#include <cstddef>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <source_location>
#include <string>
#include <thread>

class EditableProperties;
class ComponentI;
struct GLFWwindow;

class ComponentManager {
public:
    class Iterator;

    static ComponentManager& instance();

    std::unique_ptr<ComponentI>
    createComponentFromName(std::string_view          componentTypeName,
                            const EditableProperties& properties);

    template <Componentable ComponentType>
    std::unique_ptr<ComponentI>
    createComponent(const EditableProperties& properties) {
        return createComponentFromName(type_name<ComponentType>(), properties);
    }

    Iterator begin();
    Iterator end();

    void loadScripts(std::optional<std::function<void()>> reloadCallback
                     = std::nullopt);

    bool shouldLoadScripts(GLFWwindow* window);

private:
    ComponentManager();
    void listenForScriptsUpdate(std::stop_token stop_token);

    std::map<std::string, std::function<std::unique_ptr<ComponentI>(
                            const EditableProperties& properties)>>
      mStaticComponentFactories;

    std::map<std::string, std::function<std::unique_ptr<ComponentI>(
                            const EditableProperties& properties)>>
      mDynamicComponentFactories;

    HMODULE    mLibraryHandle{ nullptr };
    bool       mNeedToUpdateScripts{ false };
    std::mutex mFlagMutex;

    // Must be listed last
    std::jthread mListenerThread;

    // Iterator
public:
    class Iterator {
    public:
        friend class ComponentManager;

        using iterator_category = std::forward_iterator_tag;
        using value_type        = std::string;
        using difference_type   = std::ptrdiff_t;
        using pointer           = const std::string*;
        using reference         = const std::string&;

        reference operator*() const;
        Iterator& operator++();
        Iterator  operator++(int);
        bool      operator==(const Iterator& other) const;
        bool      operator!=(const Iterator& other) const;

    private:
        Iterator(ComponentManager*                                 owner,
                 std::map<std::string,
                          std::function<std::unique_ptr<ComponentI>(
                            const EditableProperties&)>>::iterator iterator,
                 bool                                              inStatic);

        ComponentManager* mOwner;
        bool              mInStaticNames{ true };
        std::map<std::string, std::function<std::unique_ptr<ComponentI>(
                                const EditableProperties&)>>::iterator
          mMapIterator;
    };
};

#endif