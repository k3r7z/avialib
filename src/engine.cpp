#include "../include/engine.h"
#include <assert.h>

    
engine_t::engine_t(double max_thrust)
    : MAX_THRUST(max_thrust),
      thr_pos(0)
{ }

double engine_t::max_thrust() {
    return MAX_THRUST;
}
    

int engine_t::throttle_pos(){
    return thr_pos;
}


void engine_t::set_throttle_pos(int pos){ 
    assert(0 <= pos && pos < 101);
    thr_pos = pos;
}
