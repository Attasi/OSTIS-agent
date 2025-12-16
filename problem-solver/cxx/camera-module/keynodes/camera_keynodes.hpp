#pragma once
#include <sc-memory/sc_keynodes.hpp>

class CameraKeynodes : public ScKeynodes
{
public:
    static inline ScKeynode const action_find_min_cameras{
        "action_find_min_cameras", ScType::ConstNodeClass};

    static inline ScKeynode const nrel_covers{
        "nrel_covers", ScType::ConstNodeNonRole};

    static inline ScKeynode const concept_camera{"concept_camera", ScType::ConstNodeClass};
    static inline ScKeynode const concept_zone{"concept_zone", ScType::ConstNodeClass};

    // Ролевые отношения для передачи аргументов (если потребуется)
    static inline ScKeynode const rrel_1{"rrel_1", ScType::ConstNodeRole};
    static inline ScKeynode const rrel_2{"rrel_2", ScType::ConstNodeRole};
};