#include "../include/aircraft.h"

aircraft_t::aircraft_t(
		       vec3_t r0,
		       vec3_t v0,
		       vec3_t a0,
		       double mass,
		       engine_t engine,
		       vec3_t forward_dir
		       ) :
    pos(r0),
    vel(v0),
    acc(a0),
    M(mass),
    eng(engine),
    fwd_dir(forward_dir)
{

}


vec3_t aircraft_t::forward_direction(){
    return fwd_dir;
}


double aircraft_t::max_thrust(){
    return eng.max_thrust();
}


int aircraft_t::throttle_pos(){
    return eng.throttle_pos();
}


vec3_t aircraft_t::position(){
    return pos;
}

double aircraft_t::mass(){
    return M;
}


vec3_t aircraft_t::velocity(){
    return vel;
}

vec3_t aircraft_t::acceleration(){
    return acc;
}


void aircraft_t::set_position(vec3_t position){
    pos = position;
}


void aircraft_t::set_velocity(vec3_t velocity){
    vel = velocity;
}


void aircraft_t::set_acceleration(vec3_t acceleration){
    acc = acceleration;
}

void aircraft_t::set_throttle_pos(int pos){
    eng.set_throttle_pos(pos);
}
