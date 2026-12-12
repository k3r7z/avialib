#include "../include/aircraft.h"
#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <glm/trigonometric.hpp>
#include <string>
#include <cmath>
#include <sstream>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/vec3.hpp>
#include <stdexcept>
#include <vector>

using avialib::aircraft_t;

aircraft_t::aircraft_t(const aircraft_configuration_t &config)
    : position_(config.position),
      velocity_(config.velocity),
      acceleration_(config.acceleration),
      axes_(config.axes),
      mass_(config.mass),
      engines_(config.engines)
{
    constexpr double error_margin = 1e-6;
    if(mass_ <= 0.0)
	throw std::invalid_argument("aircraft mass must be positive");

    if(engines_.empty())
	throw std::invalid_argument("aircraft needs at least one engine");

    
    // Check the axes matrix is orthonormal by checking A'A = I
    glm::dmat3 gram_matrix = glm::transpose(axes_) * axes_;
    for(int col = 0; col < 3; ++col)
	for(int row = 0; row < 3; ++row)
	    if( std::abs(gram_matrix[col][row] - (col == row ? 1.0 : 0.0)) > error_margin)
		throw std::invalid_argument("axes must be orthonormal");

    // Check axes vectors use the right hand convention
    if( std::abs(glm::determinant(axes_) - 1.0) > error_margin )
	throw std::invalid_argument("axes vectors should form a right-handed basis");
}


glm::dvec3 aircraft_t::forward() const
{
    return axes_[0];
}


glm::dvec3 aircraft_t::right() const
{
    return axes_[1];
}


glm::dvec3 aircraft_t::up() const
{
    return axes_[2];
}

glm::dmat3 aircraft_t::axes() const
{
    return axes_;
}


double aircraft_t::max_thrust() const
{
    double total = 0.0;
    for(std::size_t i = 0; i < engines_.size(); ++i)
	total += engines_[i].max_thrust();
    return total;
}


double aircraft_t::current_thrust() const
{
    double total = 0.0;
    for(std::size_t i = 0; i < engines_.size(); ++i)
	total += engines_[i].current_thrust();
    return total;
}


glm::dvec3 aircraft_t::position() const
{
    return position_;
}


double aircraft_t::mass() const
{
    return mass_;
}


glm::dvec3 aircraft_t::velocity() const
{
    return velocity_;
}


double aircraft_t::heading() const
{
    double ang_deg = glm::degrees(std::atan2(axes_[0].x, axes_[1].y));
    return ang_deg < 0 ? ang_deg += 360 : ang_deg;
}


glm::dvec3 aircraft_t::acceleration() const
{
    return acceleration_;
}


void aircraft_t::set_position(glm::dvec3 position)
{
    position_ = position;
}


void aircraft_t::set_velocity(glm::dvec3 velocity)
{
    velocity_ = velocity;
}


void aircraft_t::set_acceleration(glm::dvec3 acceleration)
{
    acceleration_ = acceleration;
}



int aircraft_t::powerplant_size() const
{
    return engines_.size();
}


void aircraft_t::set_throttle(const std::vector<double> &setting)
{
    if(setting.size() != engines_.size()){
	std::stringstream stream;
	stream << "throttle setting has " << setting.size() << " values, but the aircraft has " << engines_.size() << " engine(s)";
	throw std::invalid_argument(stream.str());
    }
    
    for(std::size_t i = 0; i < engines_.size(); ++i)
	engines_[i].set_throttle(setting[i]);
}

void aircraft_t::set_throttle(std::size_t engine, double value)
{
    if(value < 0.0 || 1.0 < value)
	throw std::invalid_argument("throttle value is outside [0.0, 1.0]");
    
    engines_[engine].set_throttle(value);
}

