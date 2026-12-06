#include <GL/gl.h>
#define STB_IMAGE_IMPLEMENTATION
#include "../include/aircraft_sprite.h"
#include <cassert>
#include "stb/stb_image.h"


aircraft_sprite_t::aircraft_sprite_t()
{
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load(this->texture_path, &width, &height, &channels, 4);
    assert(pixels != nullptr);

    glGenTextures(1, &this->texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

    stbi_image_free(pixels);
}



aircraft_sprite_t::~aircraft_sprite_t()
{
    glDeleteTextures(1, &this->texture_id);
}


