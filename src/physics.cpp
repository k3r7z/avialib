#include "../include/physics.h"
#include "../include/algebra.h"
#include "../include/aircraft.h"


void update_dynamics(aircraft_t *a, double dt){
    double mass = a->mass();
    vec3_t fwd_dir = a->forward_direction();
    double max_thrust = a->max_thrust();
    double thr_coef = (double) a->throttle_pos() / 100;
    double current_thr = max_thrust * thr_coef;

    vec3_t total_force = {
	fwd_dir.x * current_thr,
	fwd_dir.y * current_thr,
	fwd_dir.z * current_thr,
    };

    vec3_t acceleration = {
	total_force.x / mass,
	total_force.y / mass,
	total_force.z / mass
    };
    a->set_acceleration(acceleration);

    vec3_t current_vel = a->velocity();
    vec3_t new_vel = {
	current_vel.x += acceleration.x * dt,
	current_vel.y += acceleration.y * dt,
	current_vel.z += acceleration.z * dt
    };
    a->set_velocity(new_vel);

    vec3_t current_pos = a->position();
    vec3_t new_pos = {
        current_pos.x += new_vel.x * dt,
	current_pos.y += new_vel.y * dt,
	current_pos.z += new_vel.z * dt
    };
    a->set_position(new_pos);
}
