#include "../include/engine.h"
#include <assert.h>
#include <algorithm>

using avialib::Engine;
    
Engine::Engine(double max_thrust)
    : MAX_THRUST(max_thrust),
      throttle_setting(0.0)
{
    
}

double Engine::max_thrust() const
{
    return MAX_THRUST;
}
    

double Engine::current_thrust() const
{
    return throttle_setting * MAX_THRUST;
}


void Engine::set_throttle(double setting)
{
    throttle_setting = std::clamp(setting, 0.0, 1.0);
}
