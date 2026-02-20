#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/GraphicsEventHandler.h"
#include <tuple>

namespace GP2D::Window
{
	struct GP2D_API WindowEvents
	{
		typedef std::tuple<int, char* > ERROR_ARGS;
		typedef GLFWwindow* KEY_STROKE_ARGS;
		typedef GLFWwindow* MOUSE_BUTTON_ARGS;
		typedef std::tuple<GLFWwindow*, unsigned int> CHARACTER_ARGS;
		typedef std::tuple<int, int> SCREEN_RESIZE_ARGS;

		// Takes the error, and description
		static GraphicsEventHandler<ERROR_ARGS> s_ErrorEventHandler;
		// Takes GLFWwindow*. Use GetKeyState(int) to detect keys
		static GraphicsEventHandler<KEY_STROKE_ARGS> s_KeyStrokeEventHandler;
		// Takes GLFWwindow*. Use GeyKeyState(int) to detect mouse buttons
		static GraphicsEventHandler<MOUSE_BUTTON_ARGS> s_MouseButtonEventHandler;
		// Takes GLFWwindow* and the codepoint
		static GraphicsEventHandler<CHARACTER_ARGS> s_CharacterEventHandler;
		// Takes width and height as arguments
		static GraphicsEventHandler<SCREEN_RESIZE_ARGS> s_ScreenResizeEventHandler;
	};
}