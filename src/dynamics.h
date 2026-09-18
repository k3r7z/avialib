#ifndef DYNAMICS_H
#define DYNAMICS_H

#include "aircraft_t.h"


void update_dynamics(aircraft_t *aircraft, double dt){
    aircraft->velocity.x += aircraft->acceleration.x * dt;
    aircraft->velocity.y += aircraft->acceleration.y * dt;
    aircraft->velocity.z += aircraft->acceleration.z * dt;
	
    aircraft->position.x += aircraft->velocity.x * dt;
    aircraft->position.y += aircraft->velocity.y * dt;
    aircraft->position.z += aircraft->velocity.z * dt;
}



#endif
