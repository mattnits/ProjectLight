#include "UserInput.h"
#include "../Events/Events.h"
#include "../../Utils/Utils.cpp"
#include "../Renderer/Renderer.h"

GLFWwindow* UserInput::m_Window = nullptr;
int UserInput::m_ScrollRatio = 1;
bool UserInput::m_IsPressed = false;

void UserInput::Init(GLFWwindow* window) {
	UserInput::m_Window = window;
	glfwSetKeyCallback(window, KeyCallback);
	glfwSetMouseButtonCallback(window, MouseCallback);
}

void UserInput::Destroy() {
	UserInput::m_Window = nullptr;
}

void MouseCallback(GLFWwindow* window, int button, int action, int mods) {
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) {
        return;
    }
}

void UserInput::IsScrollWheelMoved() {
	auto state = glfwSetScrollCallback(m_Window, ScrollCallback);
}

std::pair<float, float> UserInput::GetMousePosition() {
	double x, y;
	glfwGetCursorPos(m_Window, &x, &y);

	return { (float)x, (float)y };
}

void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
	UserInput::SetScrollRatio(yoffset);
    Renderer::UpdateCamera(0, 0, -yoffset);
	std::cout << UserInput::GetScrollRatio() << "\n";
}

void KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods) {
	// ESCAPE
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		EventSystem::AddEvent(ADDRESS_APPLICATION, ACTION_OPEN_SHUTDOWN);
	}

	if (key == GLFW_KEY_W) {
		// EventSystem::AddEvent(ADDRESS_RENDERER, ACTION_MOVE_UP);
        Renderer::UpdateCamera(0, 1, 0);
	}
	if (key == GLFW_KEY_A) {
		// EventSystem::AddEvent(ADDRESS_RENDERER, ACTION_MOVE_LEFT);
        Renderer::UpdateCamera(-1, 0, 0);
	}
	if (key == GLFW_KEY_S) {
		// EventSystem::AddEvent(ADDRESS_RENDERER, ACTION_MOVE_DOWN);
        Renderer::UpdateCamera(0, -1, 0);
	}
	if (key == GLFW_KEY_D) {
		// EventSystem::AddEvent(ADDRESS_RENDERER, ACTION_MOVE_RIGHT);
        Renderer::UpdateCamera(1, 0, 0);
	}
    if (key == GLFW_MOUSE_BUTTON_MIDDLE) {
		// EventSystem::AddEvent(ADDRESS_RENDERER, ACTION_MOVE_RIGHT);
        Renderer::UpdateCamera(1, 0, 0);
	}
}