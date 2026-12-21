#pragma once
#include "Scene.h"
#include <map>

#include "exercise_3/Scene1.h"
#include "exercise_3/Scene2.h"
#include "exercise_3/Scene3.h"
#include "exercise_3/Scene4.h"
#include "exercise_3/Scene5.h"

using SceneCreator = std::function<std::unique_ptr<Scene>()>;

template <typename T>
SceneCreator creator() {
    return []()
    { return std::make_unique<T>(); };
}

std::map<std::string, SceneCreator> scenesCreators = {
    {"Demo Scene", creator<Scene>()},
    {"Single Step", creator<ex3::Scene1>()},
    {"Explicit simulation", creator<ex3::Scene2>()},
    {"Implicit simulation", creator<ex3::Scene3>()},
    {"Interactive simulation", creator<ex3::Scene4>()},
    {"3D simulation", creator<ex3::Scene5>()},
};
