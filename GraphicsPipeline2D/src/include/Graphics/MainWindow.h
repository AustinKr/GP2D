#pragma once
//#include "GL/glew.h"
//// If none of the inclusion macros are defined, the standard OpenGL GL / gl.h header(OpenGL / gl.h on macOS) is included when glfw3.h is
//#include <GLFW/glfw3.h>

#include "Graphics/dllClause.h"
#include <unordered_map>

namespace GraphicsPipeline2D
{
	//static class MasterWindow
	//{
	//private:
	//	static std::unordered_map<int, int> m_KeyStates;

	//	// Major internal functions

	//	static GRAPHICSPIPELINE2D_API int InitializeGLFW();
	//	static GRAPHICSPIPELINE2D_API void CreateMainWindow();
	//	static GRAPHICSPIPELINE2D_API void SetGLFWEventCallbacks();

	//	// Callbacks

	//	static GRAPHICSPIPELINE2D_API void FrameBufferSize_Callback(GLFWwindow* pWindow, int width, int height);
	//	static GRAPHICSPIPELINE2D_API void Key_Callback(GLFWwindow* pWindow, int key, int scancode, int action, int mods);
	//	static GRAPHICSPIPELINE2D_API void Character_Callback(GLFWwindow* pWindow, unsigned int codepoint);
	//	static GRAPHICSPIPELINE2D_API void MouseButton_Callback(GLFWwindow* pWindow, int button, int action, int mods);
	//public:
	//	static const char* const p_WindowTitle;
	//	static GLFWwindow* p_glfwWindow;

	//	//// The graphics pipeline
	//	//static SandboxEngine::GraphicsPipeline::GraphicsPipeline2D Pipeline;
	//	//// The graphical user interface system
	//	//static SandboxEngine::GUISystem::GUISystem GraphicalUserInterfaceSystem;

	//	//// Has no arguments. Use GetKeyState(int) to detect keys
	//	//static Event::EventHandler<void*> KeyStrokeEventHandler;
	//	//// Has no arguments. Use GeyKeyState(int) to detect mouse buttons
	//	//static Event::EventHandler<void*> MouseButtonEventHandler;
	//	//// Has int[2] with width and height as arguments
	//	//static Event::EventHandler<int[2]> ScreenResizeEventHandler;

	//	// Initializes glfw and glew and creates a window.
	//	static GRAPHICSPIPELINE2D_API void InitializeWindow();
	//	static GRAPHICSPIPELINE2D_API void Release();

	//	/// <returns>GLFW_RELEASE or GLFW_PRESS and includes mouse buttons</returns>
	//	static GRAPHICSPIPELINE2D_API int GetKeyState(int glfwKey);
	//};
}