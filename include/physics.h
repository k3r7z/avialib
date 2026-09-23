/**
   @file physics.h
   @brief Core physics for the flight simulator
*/

#ifndef PHYSICS
#define PHYSICS
#include "aircraft.h"
#include "algebra.h"


/**
   @brief This function updates aircraft movement using Newton's laws and the time interval between frames
   @param[in, out] a  Pointer to the aircraft instance.
   @param[in]      dt Step time between frames.
 */
void update_dynamics(aircraft_t *a, double dt);



#endif
