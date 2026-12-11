#include "avialib.h"
#include "aircraft_sprite.h"
#include <cstddef>
#include <stdbool.h>
#include <stdio.h>
#include <array>
#include <stdlib.h>
#include <unistd.h>
#include <GLFW/glfw3.h>
#include <assert.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>


const double UPDATE_INTERVAL = 0.001;

int main(int argc, char *argv[]){

    avialib::aircraft_configuration_t config {
	.position = {0,0,0},
	.velocity = {10,0,0},
	.acceleration = {0,0,0},
	.axes = { {1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0} },
	.mass = 1000.0,
	.engines = { avialib::engine_t(1000.0) }
    };
    
    avialib::aircraft_t aircraft(config);
    aircraft_sprite_t aircraft_sprite;
    std::array<double, 4> thr_setting = {0.0};
    float ailerons_pos = 0.0;
    float stabilizer_pos = 0.0;
    const double dt = 1.0 / 240.0;

    glfwInit();
    GLFWwindow *window = glfwCreateWindow(800, 600, "Test", NULL, NULL);
    assert(window);
    glfwMakeContextCurrent(window);
    
    ImGuiContext *gui_context = ImGui::CreateContext();
    ImGui::SetCurrentContext(gui_context);
    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    while(!glfwWindowShouldClose(window)){
	glfwPollEvents();
	
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
	
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::dvec3 pos = aircraft.position();
	glm::dvec3 vel = aircraft.velocity();
	glm::dvec3 acc = aircraft.acceleration();
	aircraft_sprite.draw(aircraft);

	ImGui::Begin("Data");
	ImGui::Text("Position: <%.2f m, %.2f m, %.2f m>", pos.x, pos.y, pos.z);
	ImGui::Text("Velocity: <%.2f m/s, %.2f m/s, %.2f m/s>", vel.x, vel.y, vel.z);
	ImGui::Text("Acceleration: <%.2f m/s2, %.2f m/s2, %.2f m/s2>", acc.x, acc.y, acc.z);
	ImGui::End();

	const double min = 0.0, max = 1.0;
	ImGui::Begin("Power plant");
	for(std::size_t i = 0; i < thr_setting.size(); ++i){
	    ImGui::VSliderScalar("Throttle", ImVec2(40, 150), ImGuiDataType_Double, &thr_setting[i], &min, &max, "%.2f");
	}
	ImGui::End();

	ImGui::Begin("Surfaces");
	ImGui::SliderFloat("Ailerons", &ailerons_pos, -1.0, 1.0);
	ImGui::VSliderFloat("Vertical stabilizer", ImVec2(40, 150), &stabilizer_pos, -1.0, 1.0);
	ImGui::End();

	ImGui::Begin("Flight view");
	ImDrawList *draw_list = ImGui::GetWindowDrawList();
	ImVec2 origin = ImGui::GetCursorScreenPos();
	ImVec2 plane {origin.x + static_cast<float>(pos.x), origin.y -  static_cast<float>(pos.y)};
	draw_list->AddCircleFilled(plane, 5.0f, IM_COL32(255, 80, 80, 255));
	ImGui::End();


	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

 	aircraft.set_throttle(thr_setting);
	update_dynamics(aircraft, dt);

	glFinish();

	glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}
