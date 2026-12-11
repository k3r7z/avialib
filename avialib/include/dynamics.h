/**
 * @file
 */

#ifndef DYNAMICS_H
#define DYNAMICS_H
#include "aircraft.h"
#include <glm/detail/qualifier.hpp>

using avialib::aircraft_t;

namespace avialib {

    namespace constants {
	constexpr double SEA_LEVEL_DENSITY = 1.225;		///< kg/m3 at mean sea level
	constexpr glm::dvec3 GRAVITY {0.0, 0.0, -9.81};		///< gravity vector
    }

    /**
     * @struct environment
     * @brief Groups most relevant natural constants for the simulation
     */
    struct environment {

    };


    /**
     * @brief This function updates aircraft movement using Newton's laws and the time interval between frames
     *
     * @param[in, out] aircraft	Pointer to the aircraft instance.
     * @param[in]      dt 		Step time between frames.
     */
    void update_dynamics(avialib::aircraft_t &aircraft, double dt);

    /**
     * @brief Calculates the thrust force produced by the aircraft's power plant
     * @param aircraft The aircraft owner of the power plant
     * @return The thrust vector in newton units
     */
    static glm::dvec3 thrust_force(const aircraft_t &aircraft);


    /**
     * @brief Calcunates the drag force the atmosphere exerts on the aircraft while it's moving through it
     * @param aircraft The aircraft
     * @return The drag force vector
     */
    static glm::dvec3 drag_force(const aircraft_t &aircraft);

    
    
}





#endif
