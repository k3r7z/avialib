#include "../include/c172.h"

c172_t::c172_t(vec3_t r0, vec3_t v0, vec3_t a0, vec3_t forward_dir) :
    aircraft_t(r0, v0, a0, 762, engine_t(9000), forward_dir){
    
}
