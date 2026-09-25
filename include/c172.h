/**
 * @file
 */

#ifndef CESSNA
#define CESSNA

#include "aircraft.h"
#include "algebra.h"

/**
 * @class c172_t
 * @brief Cessna 172 abstraction
 */
class c172_t : public aircraft_t {

public:
    c172_t(vec3_t r0, vec3_t v0, vec3_t a0, vec3_t forward_dir);
    
};



#endif
