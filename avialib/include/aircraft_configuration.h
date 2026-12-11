#ifndef AIRCRAFT_CONFIGURATION_H
#define AIRCRAFT_CONFIGURATION_H


#include "engine.h"
#include <glm/vec3.hpp>
#include <glm/matrix.hpp>
#include <vector>

namespace avialib {

    /**
     * @brief Describes an aircraft initial configuration used for an aircraft instatiation
     */
    struct aircraft_configuration_t {
    	glm::dvec3 position{0.0};
	glm::dvec3 velocity{0.0};
	glm::dvec3 acceleration{0.0};
	glm::dmat3 axes;
	double mass = 0.0;
	std::vector<avialib::engine_t> engines;
    };
}

#endif
