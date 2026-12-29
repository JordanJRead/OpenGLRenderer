#ifndef MOVE_HPP
#define MOVE_HPP

#include "script.hpp"
#include "nlohmann/json.hpp"

class Move : public Script {
public:
    Move(EditableProperties& properties);
    void update(float deltaTime, SceneObject& sceneObject) override;

private:
    float mSpeed;
    bool mIsUp;
    bool mTest;
};

#endif