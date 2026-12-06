#ifndef AIRCRAFT_SPRITE_H
#define AIRCRAFT_SPRITE_H
#include "../../avialib/include/aircraft.h"

class aircraft_sprite_t{ 

 public:
    aircraft_sprite_t();
    ~aircraft_sprite_t();

    aircraft_sprite_t(const aircraft_sprite_t&) = delete;
    aircraft_sprite_t operator=(const aircraft_sprite_t&) = delete;

 private:
    const char* texture_path = "../resources/image/aircraft.png";
    unsigned int texture_id = 0;
};

#endif
