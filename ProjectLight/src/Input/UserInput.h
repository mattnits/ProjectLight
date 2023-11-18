#pragma once
#include <GLFW/glfw3.h>
#include <iostream>

class UserInput {
    public:
        static void Init(GLFWwindow* window);
        static void Destroy();

        static void IsScrollWheelMoved();
        static std::pair<float, float> GetMousePosition();

        static void SetMouseDownPosition(std::pair<float, float> coords);
        static std::pair<float, float> GetMouseDownPosition() {return m_MouseDownLocation; }


        static void SetScrollRatio(double val) { m_ScrollRatio += val; }
        static int GetScrollRatio() { return m_ScrollRatio; }
    
    private:
        static GLFWwindow* m_Window;
		static bool m_IsPressed;
        static int m_ScrollRatio;
        static std::pair<float, float> m_MouseDownLocation;
};


static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
static void KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);
static void MouseCallback(GLFWwindow* window, int button, int action, int mods);