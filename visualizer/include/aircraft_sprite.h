#ifndef AIRCRAFT_SPRITE_H
#define AIRCRAFT_SPRITE_H
#include "aircraft.h"
#include <glad/gl.h>

class aircraft_sprite_t { 

 public:
    aircraft_sprite_t(const avialib::aircraft_configuration& config);
    ~aircraft_sprite_t();
    aircraft_sprite_t(const aircraft_sprite_t&) = delete;
    aircraft_sprite_t& operator=(const aircraft_sprite_t&) = delete;
    void draw(const avialib::aircraft_t& aircrfaft);

 private:
    const char* texture_path = "../resources/images/aircraft.png";
    const char* vert_shader_path = "../resources/shaders/aircraft.vert";
    const char* frag_shader_path = "../resources/shaders/aircraft.frag";
    GLuint texture_id = 0;
    GLuint vao_id = 0;
    GLuint vbo_id = 0;
    GLuint vert_shader_id = 0;
    GLuint frag_shader_id = 0;
    GLuint shader_id = 0;

    int load_texture();
    int init_vertex();
    int init_shaders();
};

#endif
