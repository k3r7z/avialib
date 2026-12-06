#include "../include/engine.h"
#include <assert.h>
#include <algorithm>

using avialib::engine_t;
    
engine_t::engine_t(double max_thrust)
    : MAX_THRUST(max_thrust),
      throttle_setting(0.0)
{
    
}

double engine_t::max_thrust() const
{
    return MAX_THRUST;
}
    

double engine_t::current_thrust() const
{
    return throttle_setting * MAX_THRUST;
}


void engine_t::set_throttle(double setting)
{
    throttle_setting = std::clamp(setting, 0.0, 1.0);
}
