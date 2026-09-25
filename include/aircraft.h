/**
 * @file
 */

#ifndef AIRCRAFT
#define AIRCRAFT

#include "engine.h"
#include "algebra.h"

/**
 * @class aircraft_t
 * @brief Represents a real physical aircraft in the simulation environment
 */
class aircraft_t {
    
    vec3_t pos;         ///< Aircraft's position relative to the origin in meters
    vec3_t vel;         ///< Aircraft's velocity */
    vec3_t acc;         ///< Aircraft's acceleration
    double M;           ///< Aircraft's total empty mass
    vec3_t fwd_dir;     ///< Normalized vector pointing through the aircraft's nose
    engine_t eng;       ///< Power plant

public:
    /**
     *@brief Aircraft's main constructor.
     * @param [in] mass        Aircraft's total mass
     * @param [in] r0          Initial position relative to default frame of reference
     * @param [in] v0          Initial velocity
     * @param [in] a0          Initial acceleration
     * @param [in] engine      Aircraft's single engine type
     * @param [in] forward_dir Initial forward direction
     * @note It assumes a mono engine aircraft (for now)
     */
    aircraft_t(vec3_t r0, vec3_t v0, vec3_t a0, double mass, engine_t engine, vec3_t forward_dir);


    /**
     * @brief Returns aircraft's forward direction, where its nose is pointing to.
     * @return The direction vector normalized
     */
    vec3_t forward_direction();
    
    /**
     * @brief Returns aircraft's position
     * @return Current position as a 3 dimensional vector in meters
     */
    vec3_t position();

    
    /**
     * @brief Returns aircraft's velocity
     * @return Current velocity as a 3 dimensional vector in meters per second
     */
    vec3_t velocity();

    
    /**
     * @brief Returns aircraft's acceleration
     * @return Current acceleration as a 3 dimensional vector in meters per seconds squared
     */
    vec3_t acceleration();

    
    /**
     * @brief Returns aircraft's empty total mass
     * @return Total mass in kilograms
     */
    double mass();

    
    /**
     * @brief Returns throttle current position of the sole engine
     * @return Position in percentage (0-100)
     */
    int throttle_pos();

    
    /**
     * @brief Returns the maximum thrust produced by the aircraft power plant
     * @return The maximum thrust in newtons
     */
    double max_thrust();
    

    /**
     * @brief Returns aircraft maximum thrust. If it has more that one engine, the total thrust is the summatory of all engine's maximum thrusts.
     * @param [in] perc The new position in percentage
     */
    void set_throttle_pos(int perc);


    /**
     * @brief Sets aircraft current position
     * @param [in] pos The new position
     */
    void set_position(vec3_t pos);


    /**
     * @brief Sets aircraft current velocity
     * @param [in] vel The new velocity
     */
    void set_velocity(vec3_t vel);


    /**
     * @brief Sets aircraft's current acceleration
     * @param [in] acc The new acceleration
     */
    void set_acceleration(vec3_t acc);
};

#endif
