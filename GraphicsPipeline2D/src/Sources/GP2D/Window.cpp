#include "GP2D/Window.h"

namespace GraphicsPipeline2D
{
	std::unordered_map<int, int> Window::m_KeyStates;

	Event::EventHandler<std::tuple<int, char*>> Window::ErrorEventHandler;
	Event::EventHandler<GLFWwindow*> Window::KeyStrokeEventHandler;
	Event::EventHandler<GLFWwindow*> Window::MouseButtonEventHandler;
	Event::EventHandler<std::tuple<GLFWwindow*, unsigned int>> Window::CharacterEventHandler;
	Event::EventHandler<std::tuple<int, int>> Window::ScreenResizeEventHandler;

	void Window::SetWindowHints()
	{
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	}

	bool Window::CreateGLFWWindow()
	{
		// Get monitor
		GLFWmonitor* pMonitor = nullptr;
		if (ShouldStartFullScreen)
			pMonitor = glfwGetPrimaryMonitor();
		// Try create window
		mp_Window = glfwCreateWindow(DefaultWidth, DefaultHeight, Title, pMonitor, NULL);
		if (mp_Window == nullptr)
			// Window or OpenGL context creation failed
			return false;

		glfwMakeContextCurrent(mp_Window);  // Makes the context of the window current for the calling thread
		glfwSwapInterval(1); // Set the time between buffer swaps

		// Update the viewport with the size of the frame buffer
		int width = 0, height = 0;
		glfwGetFramebufferSize(mp_Window, &width, &height);
		glViewport(0, 0, width, height);

		glClearColor(BackgroundColor.X, BackgroundColor.Y, BackgroundColor.Z, BackgroundColor.W); // Set clear color
		return true;
	}

	void Window::SetCallbacks()
	{
		// Set event callbacks
		glfwSetErrorCallback(Error_Callback);
		glfwSetFramebufferSizeCallback(mp_Window, FrameBufferSize_Callback); // Resize event
		glfwSetKeyCallback(mp_Window, Key_Callback); // Key input event
		glfwSetCharCallback(mp_Window, Character_Callback); // Character input event
		glfwSetMouseButtonCallback(mp_Window, MouseButton_Callback);
	}

	// Callbacks
	void Window::Error_Callback(int error, const char* description)
	{
#ifdef _DEBUG
		fprintf(stderr, "error: %s\n", description);
#endif
		ErrorEventHandler.InvokeEvents({ error, (char*)description });
	}
	void Window::FrameBufferSize_Callback(GLFWwindow* pWindow, int width, int height)
	{
		glViewport(0, 0, width, height); // Update the viewport to the same size as the buffer so the window coordinates are correctly computed
		
		// Invoke events
		ScreenResizeEventHandler.InvokeEvents({width, height});
	}
	void Window::Key_Callback(GLFWwindow* pWindow, int key, int scancode, int action, int mods)
	{
		if (action != GLFW_PRESS && action != GLFW_RELEASE)
			return;

		if (m_KeyStates.contains(key))
			m_KeyStates.at(key) = action;
		else
			m_KeyStates.insert(std::make_pair(key, action));

		KeyStrokeEventHandler.InvokeEvents(pWindow);
	}
	void Window::Character_Callback(GLFWwindow* pWindow, unsigned int codepoint)
	{
		CharacterEventHandler.InvokeEvents({ pWindow, codepoint });
	}
	void Window::MouseButton_Callback(GLFWwindow* pWindow, int button, int action, int mods)
	{
		if (action != GLFW_PRESS && action != GLFW_RELEASE)
			return;

		if (m_KeyStates.contains(button))
			m_KeyStates.at(button) = action;
		else
			m_KeyStates.insert(std::make_pair(button, action));

		MouseButtonEventHandler.InvokeEvents(pWindow);
	}

	void Window::TryPrintGlError(const char *pPretext)
	{
		int err = glGetError();
		if (err == GL_NO_ERROR)
			return;
		if (pPretext != nullptr)
			fprintf(stderr, pPretext);
		switch (err)
		{
		case GL_INVALID_ENUM:
			fprintf(stderr, "-gl error: invalid enum\n");
			break;
		case GL_INVALID_VALUE:
			fprintf(stderr, "-gl error: invalid value\n");
			break;
		case GL_INVALID_OPERATION:
			fprintf(stderr, "-gl error: invalid operation\n");
			break;
		case GL_INVALID_FRAMEBUFFER_OPERATION:
			fprintf(stderr, "-gl error: invalid framebuffer operation\n");
			break;
		case GL_OUT_OF_MEMORY:
			fprintf(stderr, "-gl error: out of memory\n");
			break;
		case GL_STACK_UNDERFLOW:
			fprintf(stderr, "-gl error: stack underflow\n");
			break;
		case GL_STACK_OVERFLOW:
			fprintf(stderr, "-gl error: stack overflow\n");
			break;
		}
	}

	GLFWwindow* Window::Initialize()
	{
		// Try initialize glfw
		if (!glfwInit())
		{
			fprintf(stderr, "failed to initialize glfw: ");
			TryPrintGlError();
			return nullptr;
		}
		
		// Try create window(which also sets the context needed for glew)
		SetWindowHints();
		if (!CreateGLFWWindow())
		{
			fprintf(stderr, "failed to create window: ");
			TryPrintGlError();
			return nullptr;
		}

		// Try initialize glew
		GLenum err = glewInit();
		if (GLEW_OK != err)
		{
			/* Problem: glewInit failed, something is seriously wrong. */
			fprintf(stderr, "failed to initialize glew: ");
			fprintf(stderr, "Error: %s\n", glewGetErrorString(err));
			return nullptr;
		}
		
		SetCallbacks();
		return mp_Window;
	}
	void Window::Destroy()
	{
		glfwDestroyWindow(mp_Window);
		mp_Window = nullptr;
	}

	void Window::ProcessEvents()
	{
		glfwSwapBuffers(mp_Window);
		glfwPollEvents();
	}

	int Window::GetKeyState(int glfwKey)
	{
		if (m_KeyStates.contains(glfwKey))
			return m_KeyStates.at(glfwKey);

		return GLFW_RELEASE;
	}

	void Window::TerminateGLFW()
	{
		glfwTerminate();
	}
}