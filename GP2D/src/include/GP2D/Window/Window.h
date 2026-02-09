#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"

#include "GP2D/Window/WindowProperties.h"

#include <unordered_map>

namespace GP2D::Window
{
	// A window that uses the glfw3 and glew libraries
	class GP2D_API Window
	{
	private:
		static std::unordered_map<int, int> m_KeyStates;
		static GLFWwindow* mp_Window;

		static void SetWindowHints();
		static bool CreateGLFWWindow();
		static void SetCallbacks();

		// Callbacks
		static void Error_Callback(int error, const char* description);
		static void FrameBufferSize_Callback(GLFWwindow* pWindow, int width, int height);
		static void Key_Callback(GLFWwindow* pWindow, int key, int scancode, int action, int mods);
		static void Character_Callback(GLFWwindow* pWindow, unsigned int codepoint);
		static void MouseButton_Callback(GLFWwindow* pWindow, int button, int action, int mods);
	public:
		Window() = delete;

		static void TryPrintGlError(const char* pPretext = nullptr);

		static WindowProperties s_Properties;

		// Initializes glfw, glew, sets hints, creates the window, and sets glfw callbacks
		// Set all necessary parameters prior to calling this function
		static GLFWwindow* Initialize();
		static void Destroy();

		static void ProcessEvents();

		/// <returns>GLFW_RELEASE or GLFW_PRESS and includes mouse buttons</returns>
		static int GetKeyState(int glfwKey);

		// this should be called when glfw is no longer used by any windows
		static void TerminateGLFW();
	};
}