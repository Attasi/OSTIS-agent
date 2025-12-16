#include "camera_module.hpp"
#include "agent/find_min_cameras_agent.hpp"

SC_MODULE_REGISTER(CameraModule)
    ->Agent<FindMinCamerasAgent>();