#pragma once

#include "Framework.h"
#include "dllClause.h"

#include "Event/EventHandler.h"
#include "Math/math.h"

#include <tuple>
#include <unordered_map>


namespace GraphicsPipeline2D
{
	// TODO: Consider making Window static
	// A window that uses the glfw3 and glew libraries
	// note: there should only ever be one window instance
	class Window
	{
	private:
		static std::unordered_map<int, int> m_KeyStates;
		GLFWwindow* mp_Window;

		GRAPHICSPIPELINE2D_API void SetWindowHints();
		GRAPHICSPIPELINE2D_API bool CreateGLFWWindow();
		GRAPHICSPIPELINE2D_API void SetCallbacks();

		// Callbacks
		static GRAPHICSPIPELINE2D_API void Error_Callback(int error, const char* description);
		static GRAPHICSPIPELINE2D_API void FrameBufferSize_Callback(GLFWwindow* pWindow, int width, int height);
		static GRAPHICSPIPELINE2D_API void Key_Callback(GLFWwindow* pWindow, int key, int scancode, int action, int mods);
		static GRAPHICSPIPELINE2D_API void Character_Callback(GLFWwindow* pWindow, unsigned int codepoint);
		static GRAPHICSPIPELINE2D_API void MouseButton_Callback(GLFWwindow* pWindow, int button, int action, int mods);
	public:
		static GRAPHICSPIPELINE2D_API void TryPrintGlError(const char *pPretext = nullptr);

		// Takes the error, and description
		static Event::EventHandler<std::tuple<int, char*>> ErrorEventHandler;
		// Takes GLFWwindow*. Use GetKeyState(int) to detect keys
		static Event::EventHandler<GLFWwindow*> KeyStrokeEventHandler;
		// Takes GLFWwindow*. Use GeyKeyState(int) to detect mouse buttons
		static Event::EventHandler<GLFWwindow*> MouseButtonEventHandler;
		// Takes GLFWwindow* and the codepoint
		static Event::EventHandler<std::tuple<GLFWwindow*, unsigned int>> CharacterEventHandler;
		// Takes width and height as arguments
		static Event::EventHandler<std::tuple<int,int>> ScreenResizeEventHandler;

		int DefaultWidth;
		int DefaultHeight;
		bool ShouldStartFullScreen;
		const char* Title;
		Math::float4 BackgroundColor;

		// Initializes glfw, glew, sets hints, creates the window, and sets glfw callbacks
		// Set all necessary parameters prior to calling this function
		GRAPHICSPIPELINE2D_API GLFWwindow* Initialize();
		GRAPHICSPIPELINE2D_API void Destroy();

		GRAPHICSPIPELINE2D_API void ProcessEvents();

		/// <returns>GLFW_RELEASE or GLFW_PRESS and includes mouse buttons</returns>
		static GRAPHICSPIPELINE2D_API int GetKeyState(int glfwKey);

		// this should be called when glfw is no longer used by any windows
		static GRAPHICSPIPELINE2D_API void TerminateGLFW();
	};
}