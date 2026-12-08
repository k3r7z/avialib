#define STB_IMAGE_IMPLEMENTATION
#include <GL/gl.h>
#include <GL/glext.h>
#include <cstdio>
#include "aircraft_sprite.h"
#include <cassert>
#include "stb/stb_image.h"


aircraft_sprite_t::aircraft_sprite_t(const avialib::aircraft_configuration& config)
{
    assert(load_texture() == 0);
    assert(init_vertex() == 0);
    assert(init_shaders() == 0);
}


int aircraft_sprite_t::load_texture()
{
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load(this->texture_path, &width, &height, &channels, 4);
    if(pixels == nullptr)
	return 1;

    glGenTextures(1, &this->texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

    stbi_image_free(pixels);
    return 0;
}


int aircraft_sprite_t::init_vertex()
{
    const float vertex[] = {
	-0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  1.0f, 1.0f,

        -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.0f, 1.0f
    };
    constexpr GLsizei stride = 4 * sizeof(float);

    // Create Vertex Array Object
    glGenVertexArrays(1, &vao_id);

    // Create Vertex Buffer Object
    glGenBuffers(1, &vbo_id);

    // Bind created VAO
    glBindVertexArray(vao_id);

    // Bind VBO to GL_ARRAY_BUFFER
    glBindBuffer(GL_ARRAY_BUFFER, vbo_id);

    // Upload vertex data to the VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex), vertex, GL_STATIC_DRAW);

    // How to interpret first attribute: Positions
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(0));

    // How to interpret second attribute: Texture coordinates
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(2 * sizeof(float)));

    // Unbind VBO from GL_ARRAY_BUFFER
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // Unbind VAO
    glBindVertexArray(0);

    return 0;
}


int aircraft_sprite_t::init_shaders()
{
    int return_status = 0;
    vert_shader_id = compile_shader(GL_VERTEX_SHADER, vert_shader_path);
    frag_shader_id = compile_shader(GL_FRAGMENT_SHADER, frag_shader_path);

    if(vert_shader_id == 0 || frag_shader_id == 0){
	return_status = 1;
	goto delete_shaders;
    }

    this->shader_id = glCreateProgram();
    glAttachShader(shader_id, vert_shader_id);
    glAttachShader(shader_id, frag_shader_id);
    glLinkProgram(shader_id);

    int program_status = 0;
    glGetProgramiv(shader_id, GL_LINK_STATUS, &program_status);

    if(program_status == 0){
	char log[512];
	glGetProgramInfoLog(shader_id, sizeof(log), nullptr, log);
	fprintf(stderr, "Shader link error: %s\n", log);
	return_status = 1;
    }

    glDetachShader(shader_id, vert_shader_id);
    glDetachShader(shader_id, frag_shader_id);
    glDeleteProgram(shader_id);

 delete_shaders:
    glDeleteShader(vert_shader_id);
    glDeleteShader(frag_shader_id);

    return return_status;
}


aircraft_sprite_t::~aircraft_sprite_t()
{
    glDeleteTextures(1, &texture_id);
    glDeleteBuffers(1, &vbo_id);
    glDeleteVertexArrays(1, &vao_id);
    glDeleteShader(vert_shader_id);
    glDeleteShader(frag_shader_id);
    glDeleteProgram(shader_id);
}


void aircraft_sprite_t::draw(const avialib::aircraft_t& aircrfaft)
{
    
}
