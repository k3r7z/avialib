#include "../include/dynamics.h"
#include "../include/aircraft.h"
#include <glm/ext/matrix_double3x3.hpp>
#include <glm/ext/vector_double3.hpp>
#include <glm/vec3.hpp>


void avialib::update_dynamics(avialib::aircraft_t &aircraft, double dt)
{
    /* Calculate the net force vector */
    glm::dvec3 net_force = thrust_force(aircraft) + drag_force(aircraft);

    /* Calculate the acceleration by using Newton's second law */
    glm::dvec3 acceleration = net_force / aircraft.mass();

    const glm::dvec3 velocity = aircraft.acceleration() + acceleration * dt;
    const glm::dvec3 position = aircraft.position() + velocity * dt;

    aircraft.set_acceleration(acceleration);
    aircraft.set_velocity(velocity);
    aircraft.set_position(position);
}

glm::dvec3 avialib::thrust_force(const aircraft_t &aircraft)
{
    return aircraft.current_thrust() * aircraft.forward();   
}


glm::dvec3 avialib::drag_force(const aircraft_t &aircraft)
{
    return glm::dvec3(0.0);
}
