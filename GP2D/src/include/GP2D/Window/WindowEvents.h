#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/IGraphicsEventHandler.h"
#include <tuple>

namespace GP2D::Window
{
	struct GP2D_API WindowEvents
	{
		//// Takes the error, and description
		//Event::EventHandler<std::tuple<int, char*>> ErrorEventHandler;
		//// Takes GLFWwindow*. Use GetKeyState(int) to detect keys
		//Event::EventHandler<GLFWwindow*> KeyStrokeEventHandler;
		//// Takes GLFWwindow*. Use GeyKeyState(int) to detect mouse buttons
		//Event::EventHandler<GLFWwindow*> MouseButtonEventHandler;
		//// Takes GLFWwindow* and the codepoint
		//Event::EventHandler<std::tuple<GLFWwindow*, unsigned int>> CharacterEventHandler;
		//// Takes width and height as arguments
		//Event::EventHandler<std::tuple<int, int>> ScreenResizeEventHandler;

		typedef std::tuple<int, char* > ERROR_ARGS;
		typedef GLFWwindow* KEY_STROKE_ARGS;
		typedef GLFWwindow* MOUSE_BUTTON_ARGS;
		typedef std::tuple<GLFWwindow*, unsigned int> CHARACTER_ARGS;
		typedef std::tuple<int, int> SCREEN_RESIZE_ARGS;

		// Takes the error, and description
		static IGraphicsEventHandler<ERROR_ARGS> *p_ErrorEventHandler;
		// Takes GLFWwindow*. Use GetKeyState(int) to detect keys
		static IGraphicsEventHandler<KEY_STROKE_ARGS> *p_KeyStrokeEventHandler;
		// Takes GLFWwindow*. Use GeyKeyState(int) to detect mouse buttons
		static IGraphicsEventHandler<MOUSE_BUTTON_ARGS> *p_MouseButtonEventHandler;
		// Takes GLFWwindow* and the codepoint
		static IGraphicsEventHandler<CHARACTER_ARGS> *p_CharacterEventHandler;
		// Takes width and height as arguments
		static IGraphicsEventHandler<SCREEN_RESIZE_ARGS> *p_ScreenResizeEventHandler;

		static void Initialize();
		static void Release();
	};
}