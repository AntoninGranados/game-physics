#pragma once

#include "Scene.h"
#include <map>

#include "Exercice.h"

#include "SceneDemo.h"

#ifdef EXERCICE_0
#include "exercice_0/Scene0.h"
#endif // EXERCICE_0

#ifdef EXERCICE_1
#include "exercice_1/Scene1.h"
#include "exercice_1/Scene2.h"
#include "exercice_1/Scene3.h"
#include "exercice_1/Scene4.h"
#endif // EXERCICE_1

#ifdef EXERCICE_2
#include "exercice_2/Scene1.h"
#include "exercice_2/Scene2.h"
#include "exercice_2/Scene3.h"
#include "exercice_2/Scene4.h"
#endif // EXERCICE_2

#ifdef EXERCICE_3
#include "exercice_3/Scene1.h"
#include "exercice_3/Scene2.h"
#include "exercice_3/Scene3.h"
#include "exercice_3/Scene4.h"
#include "exercice_3/Scene5.h"
#endif // EXERCICE_3

using SceneCreator = std::function<std::unique_ptr<Scene>()>;

template <typename T>
SceneCreator creator()
{
    return []()
    { return std::make_unique<T>(); };
}

std::map<std::string, SceneCreator> scenesCreators = {
    {"Demo Scene", creator<SceneDemo>()},

#ifdef EXERCICE_0
    {PREFIX(0, 0) "Main", creator<ex0::Scene0>()},
#endif // EXERCICE_0

#ifdef EXERCICE_1
    {PREFIX(1, 1) "Single Step", creator<ex1::Scene1>()},
    {PREFIX(1, 2) "Euler Simulation", creator<ex1::Scene2>()},
    {PREFIX(1, 3) "Midpoint Simulation", creator<ex1::Scene3>()},
    {PREFIX(1, 4) "Complex Simulation", creator<ex1::Scene4>()},
#endif // EXERCICE_1

#ifdef EXERCICE_2
    {PREFIX(2, 1) "Single Step", creator<ex2::Scene1>()},
    {PREFIX(2, 2) "Simulation", creator<ex2::Scene2>()},
    {PREFIX(2, 3) "Collision", creator<ex2::Scene3>()},
    {PREFIX(2, 4) "Complex Simulation", creator<ex2::Scene4>()},
#endif // EXERCICE_2

#ifdef EXERCICE_3
    {PREFIX(3, 1) "Single Step", creator<ex3::Scene1>()},
    {PREFIX(3, 2) "Explicit Simulation", creator<ex3::Scene2>()},
    {PREFIX(3, 3) "Implicit Simulation", creator<ex3::Scene3>()},
    {PREFIX(3, 4) "Interactive Simulation", creator<ex3::Scene4>()},
    {PREFIX(3, 5) "3D Simulation", creator<ex3::Scene5>()},
#endif // EXERCICE_3

};
