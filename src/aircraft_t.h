#ifndef AIRCRAFT
#define AIRCRAFT
#include "vector3d.h"

class aircraft_t {
    vector3d position, velocity, acceleration;
    double mass;
    
    aircraft_t(vector3d position, vector3d velocity, vector3d acceleration, double mass) :
	position(position),
	velocity(velocity),
	acceleration(acceleration),
	mass(mass)
    {

    }
    

};

#endif
