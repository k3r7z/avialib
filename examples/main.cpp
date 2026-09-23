#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include "../include/algebra.h"
#include "../include/physics.h"
#include "../include/c172.h"


const double UPDATE_INTERVAL = 0.001;


int main(int argc, char *argv[]){

    vec3_t r0 = {0, 0, 0};
    vec3_t v0 = {0, 0, 0};
    vec3_t a0 = {0, 0, 0};
    vec3_t fwd = {0, 1, 0};
    c172_t aircraft(r0, v0, a0, fwd); 

    double dt = UPDATE_INTERVAL;
    while(true){

	update_dynamics(&aircraft, dt);

	system("clear");

	vec3_t pos = aircraft.position();
	vec3_t vel = aircraft.velocity();
	vec3_t acc = aircraft.acceleration();
	printf("Position = (%.3f, %.3f, %.3f) Velocity = (%.3f, %.3f, %.3f) Acceleration = (%.3f, %.3f, %.3f)\n",
	       pos.x, pos.y, pos.z,
	       vel.x, vel.y, vel.z,
	       acc.x, acc.y, acc.z
	       );

	usleep(1000);
    }
    
    return 0;
}
