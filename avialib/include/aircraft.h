/**
 * @file
 */

#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include "engine.h"
#include <cstddef>
#include <glm/ext/vector_double3.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <vector>

/**
 * @namespace avialib
 * @brief Aviation Simulation Library
 *
 * Common namespace for all aviation related elemets
 */

// TODO: Change name for a more explicit one?
namespace avialib
{
    struct aircraft_configuration {
    	glm::dvec3 position{0.0};
	glm::dvec3 velocity{0.0};
	glm::dvec3 acceleration{0.0};
	glm::dmat3 axes;
	double mass = 0.0;
	std::vector<avialib::engine_t> engines;
    };
    
    /**
     * @class aircraft_t
     * @brief Represents a real physical aircraft in the simulation environment
     */
    class aircraft_t
    {
    	glm::dvec3 position_;         			///< Position relative to the origin in meters
	glm::dvec3 velocity_;         			///< Velocity
	glm::dvec3 acceleration_;             		///< Acceleration
	glm::dmat3 axes_;				///< Aircraft orthonormal axes (forward, right and upwards)
	double mass_;  					///< Total aircraft mass
	std::vector<avialib::engine_t> engines_;	///< List of all engines the aircraft has

    public:
	/**
	 * @brief Main constructor.
	 *
	 * Checks all the received parameters fit requirements,
	 * e.g., mass is positive or at least one enginbe is passed
	 * 
	 * @param [in] config		Aircraft's initial configuration
	 */
        aircraft_t(const aircraft_configuration &config);


	/**
	 * @brief Returns the aircraft's forward (nose) direction
	 * @return A unit vector pointing forwards
	 */
	glm::dvec3 forward() const;

	/**
	 * @brief Returns the aircraft's right direction
	 * @return A unit vector pointing to the right
	 */
	glm::dvec3 right() const;

	/**
	 * @brief Returns the aircraft's up direction
	 * @return A unit vector pointing upwards
	 */
	glm::dvec3 up() const;


	/**
	 * @brief Returns aircraft's main axes
	 * @return An orthonormal basis with the axes pointing to the forward, right and upwards direction
	 */
	glm::dmat3 axes() const;


	/**
	 * @brief Returns aircraft's position
	 * @return Current position as a 3 dimensional vector in meters
	 */
	glm::dvec3 position() const;

    
	/**
	 * @brief Returns aircraft's velocity
	 * @return Current velocity as a 3 dimensional vector in meters per second
	 */
	glm::dvec3 velocity() const;

    
	/**
	 * @brief Returns aircraft's acceleration
	 * @return Current acceleration as a 3 dimensional vector in meters per seconds squared
	 */
	glm::dvec3 acceleration() const;

    
	/**
	 * @brief Returns aircraft's total mass
	 * @return Total mass in kilograms
	 */
	double mass() const;

    
	/**
	 * @brief Returns the current thrust produced by the power plant (all engines)
	 * @return Total thrust in newtons
	 */
	double current_thrust() const;

	/**
	 * @brief Returns the number of engines the power plant has
	 * @return The number of engines
	 */
	int powerplant_size() const;

    
	/**
	 * @brief Returns the maximum thrust produced by the aircraft power plant
	 * @return The maximum thrust in newtons
	 */
	double max_thrust() const;
    

	/**
	 * @brief Sets the power plant throttle configuration
	 * @param setting A vector of doubles, where the n-th element is the configuration of the n-th engine
	 */
	void set_throttle(const std::vector<double> &setting);


	/**
	 * @brief Sets the throttle for one engine
	 * @param engine The index of the engine from left to right from pilot's perspective
	 * @param value The value of throttle in the range [0.0, 1.0]
	 */
	void set_throttle(std::size_t engine, double value);


	/**
	 * @brief Sets aircraft current position
	 * @param [in] pos The new position
	 */
	void set_position(glm::dvec3 pos);


	/**
	 * @brief Sets aircraft current velocity
	 * @param [in] vel The new velocity
	 */
	void set_velocity(glm::dvec3 vel);


	/**
	 * @brief Sets aircraft's current acceleration
	 * @param [in] acc The new acceleration
	 */
	void set_acceleration(glm::dvec3 acc);
    };
}

#endif
