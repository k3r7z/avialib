#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <assert.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include "../include/physics.h"
#include "../include/algebra.h"
#include "../include/c172.h"


const double UPDATE_INTERVAL = 0.001;

int main(int argc, char *argv[]){

    vec3_t r0 = {0, 0, 0};
    vec3_t v0 = {0, 0, 0};
    vec3_t a0 = {0, 0, 0};
    vec3_t fwd = {0, 1, 0};
    c172_t aircraft(r0, v0, a0, fwd);
    int thr_pos = aircraft.throttle_pos();

    double dt = UPDATE_INTERVAL;

    glfwInit();
    GLFWwindow *window = glfwCreateWindow(800, 600, "Test", NULL, NULL);
    assert(window);
    glfwMakeContextCurrent(window);

    
    ImGuiContext *gui_context = ImGui::CreateContext();
    ImGui::SetCurrentContext(gui_context);
    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    
    while( glfwWindowShouldClose(window) != GLFW_TRUE ){
	glfwPollEvents();
	
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
	
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	vec3_t pos = aircraft.position();
	vec3_t vel = aircraft.velocity();
	vec3_t acc = aircraft.acceleration();

	ImGui::Begin("Throttle control");
	ImGui::VSliderInt("Throttle", ImVec2(40, 150), &thr_pos, 0, 100);
	ImGui::Text("Position: <%.2f, %.2f, %.2f>", pos.x, pos.y, pos.z);
	ImGui::Text("Velocity: <%.2f, %.2f, %.2f>", vel.x, vel.y, vel.z);
	ImGui::Text("Acceleration: <%.2f, %.2f, %.2f>", acc.x, acc.y, acc.z);
	ImGui::End();
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

 	aircraft.set_throttle_pos(thr_pos);
	update_dynamics(&aircraft, dt);

	glFinish();

	glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}
