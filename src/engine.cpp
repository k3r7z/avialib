#include "../include/engine.h"

    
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


int engine_t::throttle_up(){
    if(thr_pos < 100)
	++thr_pos;
    return thr_pos;
}

int engine_t::throttle_down(){
    if(thr_pos > 0)
	--thr_pos;
    return thr_pos;
}
