#include <iostream>
#include <sstream>

#include <GLFW/glfw3.h>

static void read_input(GLFWwindow* window);
static void display_fps(GLFWwindow* window);

int main() {
	if (!glfwInit()) {
		std::cout << "failed to initialize glfw" << std::endl;
		return 1;
	}
	std::cout << "glfw initialized" << std::endl;

	glfwWindowHint(GLFW_SAMPLES, 4);
	auto window = glfwCreateWindow(1920, 1080, "Powder", nullptr, nullptr);
	glfwMakeContextCurrent(window);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);


	while (!glfwWindowShouldClose(window)) {
		display_fps(window);
		read_input(window);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}

static void read_input(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

static void display_fps(GLFWwindow *window) {
	static auto fps = 0.0f;
	static auto last_time = 0.0f;
	auto current_time = glfwGetTime();
	++fps;

	if (current_time - last_time > 1.0f) {
		last_time = current_time;

		std::stringstream ss;
		ss << "Powder" << " - " << fps << " FPS";
		glfwSetWindowTitle(window, ss.str().c_str());
		fps = 0;
	}
}