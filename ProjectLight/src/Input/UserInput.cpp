#include "UserInput.h"
// #include "../Events/Events.h"
#include "../../Utils/Utils.cpp"
#include "../Renderer/Renderer.h"
#include "../Renderer/ThirdPersonCamera/ThirdPersonCamera.h"


GLFWwindow* UserInput::m_Window = nullptr;
int UserInput::m_ScrollRatio = 1;
bool UserInput::m_IsPressed = false;
std::pair<float, float> UserInput::m_MouseDownLocation = {0, 0};

void UserInput::Init(GLFWwindow* window) {
	UserInput::m_Window = window;
	glfwSetKeyCallback(window, KeyCallback);
	glfwSetMouseButtonCallback(window, MouseCallback);
}

void UserInput::Destroy() {
	UserInput::m_Window = nullptr;
}

void UserInput::SetMouseDownPosition(std::pair<float, float> coords) {
	UserInput::m_MouseDownLocation = coords;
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
    ThirdPersonCamera::UpdateCamera(0, 0, 0, -yoffset, glm::vec3(1, 0, 0));
	// std::cout << UserInput::GetScrollRatio() << "\n";
}

void KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods) {
	// ESCAPE
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		// EventSystem::AddEvent(ADDRESS_APPLICATION, ACTION_OPEN_SHUTDOWN);
	}

	if (key == GLFW_KEY_W) {
		// EventSystem::AddEvent(ADDRESS_PLAYER, ACTION_MOVE_UP);
        ThirdPersonCamera::UpdateCamera(0, 0, -0.10, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_A) {
		// EventSystem::AddEvent(ADDRESS_PLAYER, ACTION_MOVE_LEFT);
        // Renderer::UpdateCamera(-1, 0, 0, 1, glm::vec3(1, 0, 0));
        ThirdPersonCamera::UpdateCamera(-0.10, 0, 0, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_S) {
		// EventSystem::AddEvent(ADDRESS_PLAYER, ACTION_MOVE_DOWN);
        // Renderer::UpdateCamera(0, -1, 0, 1, glm::vec3(0, 1, 0));
        ThirdPersonCamera::UpdateCamera(0, 0, 0.10, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_D) {
		// EventSystem::AddEvent(ADDRESS_PLAYER, ACTION_MOVE_RIGHT);
        ThirdPersonCamera::UpdateCamera(0.10, 0, 0, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_UP) {
		// EventSystem::AddEvent(ADDRESS_PLAYER, ACTION_MOVE_UP);
        // Renderer::UpdateCamera(0, 0, -0.5, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_LEFT) {
		// EventSystem::AddEvent(ADDRESS_PLAYER, ACTION_MOVE_LEFT);
        // Renderer::UpdateCamera(-1, 0, 0, 1, glm::vec3(1, 0, 0));
        // Renderer::UpdateCamera(-0.5, 0, 0, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_DOWN) {
		// EventSystem::AddEvent(ADDRESS_PLAYER, ACTION_MOVE_DOWN);
        // Renderer::UpdateCamera(0, -1, 0, 1, glm::vec3(0, 1, 0));
        // Renderer::UpdateCamera(0, 0, 0.5, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_RIGHT) {
		// EventSystem::AddEvent(ADDRESS_PLAYER, ACTION_MOVE_RIGHT);
        // Renderer::UpdateCamera(0.5, 0, 0, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
		ThirdPersonCamera::UpdateCamera(0, 0.5, 0, 0, glm::vec3(1, 0, 0));
	}
	if (key == GLFW_KEY_LEFT_SHIFT && action == GLFW_PRESS) {
		ThirdPersonCamera::UpdateCamera(0, -0.5, 0, 0, glm::vec3(1, 0, 0));
	}

	if (key == GLFW_KEY_LEFT_CONTROL && action == GLFW_PRESS) {
		bool value = DefaultRenderer::GetWireframeValue();
		std::cout << value << "\n";
        DefaultRenderer::SetWireframeValue(!value);
	}
}

void MouseCallback(GLFWwindow* window, int button, int action, int mods) {
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) {
        return;
    }
	// if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS || glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_REPEAT) {
	// 	Renderer::UpdateCamera(0, 0, 0);
	// 	std::pair<float, float> temp = UserInput::GetMousePosition();
	// 	UserInput::SetMouseDownPosition(temp);
	// }
}