#ifndef AIRCRAFT
#define AIRCRAFT

#include "engine.h"
#include "algebra.h"

/** @class aircraft_t Represents a real life aircraft */
class aircraft_t {
    
    /** @brief Aircraft's position relative to the screen left upper corner. */
    vec3_t pos;

    /** @brief Aircraft's velocity. */
    vec3_t vel;

    /** @brief Aircraft's acceleration. */
    vec3_t acc;

    /** @brief Aircraft's total mass. */
    double M;

    /** @brief Aircraft's nose direction, i.e., where it's pointing to. */
    vec3_t fwd_dir;

    /** @brief Aircraft's engine. */
    engine_t eng;

public:
    /** @brief Aircraft's main constructor.
	
	@param [in] mass       Aircraft's total mass
	@param [in] r0         Initial position relative to default frame of reference
	@param [in] v0         Initial velocity
	@param [in] a0         Initial acceleration
	@param [engine] engine Aircraft's single engine type
	@param [forward_dir]   Initial forward direction
	
	@note It assumes a mono engine aircraft (for now).
     */
    aircraft_t(vec3_t r0, vec3_t v0, vec3_t a0, double mass, engine_t engine, vec3_t forward_dir);


    /** @brief Returns aircraft's forward direction, where its nose is pointing to.
	@param[out] The direction vector normalized.
    */
    vec3_t forward_direction();

    /** @brief Returns aircraft maximum thrust. If it has more that one engine, the total thrust is the summatory of all engine's maximum thrusts.
	@param[out] The total thrust in newtons.
    */
    double max_thrust();


    /** @brief Returns throttle's current position.
	@param[out] Throttle's position in percentage
     */
    int throttle_pos();
    

    /** @brief Returns aircraft's mass.
	@param[out] Aircraft's mass in kilograms.
     */
    double mass();


    /** @brief Returns current position
	@param[out] position vector
    */
    vec3_t position();
    
    /** @brief Returns current velocity
	@param[out] velocity vector
     */
    vec3_t velocity();

    /** @brief Returns current acceleration
	@param[out] acceleration vector
    */
    vec3_t acceleration();
    

    /** @brief Sets the aircraft's current acceleration.
	@param [in] acceleration The new acceleration vector
     */
    void set_acceleration(vec3_t acceleration);

    
    /** @brief Sets aircraft's current velocity.
	@param [in] velocity The new velocity vector
     */ 
    void set_velocity(vec3_t velocity);

    
    /** @brief Sets aircraft's current position.
	@param [in] position The new position vector.
    */
    void set_position(vec3_t position);
    
};

#endif
