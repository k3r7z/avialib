#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include "aircraft_t.h"
#include "vector3d.h"
#include "dynamics.h"


const double UPDATE_INTERVAL = 0.001;


int main(int argc, char *argv[]){

    vector3d r0 = {0, 0, 0};
    vector3d v0 = {10, 10, 0};
    vector3d a0 = {0, 0, 0};
    double mass = 600;
    aircraft_t aircraft(r0, v0, a0, mass);

    double dt = UPDATE_INTERVAL;
    while(true){

	update_dynamics(&aircraft, dt);

	system("clear");
	
	printf("Position = (%.3f, %.3f, %.3f) Velocity = (%.3f, %.3f, %.3f) Acceleration = (%.3f, %.3f, %.3f)\n",
	       aircraft.position.x, aircraft.position.y, aircraft.position.z,
	       aircraft.velocity.x, aircraft.velocity.y, aircraft.velocity.z,
	       aircraft.acceleration.x, aircraft.acceleration.y, aircraft.acceleration.z
	       );

	usleep(1000);
    }
    
    return 0;
}
