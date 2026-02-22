#include "GP2D/Pipeline/Window/WindowEvents.h"

namespace GP2D::Pipeline::Window
{
	// Define

	GraphicsEventHandler<WindowEvents::ERROR_ARGS> WindowEvents::s_ErrorEventHandler = {};
	GraphicsEventHandler<WindowEvents::KEY_STROKE_ARGS> WindowEvents::s_KeyStrokeEventHandler = {};
	GraphicsEventHandler<WindowEvents::MOUSE_BUTTON_ARGS> WindowEvents::s_MouseButtonEventHandler = {};
	GraphicsEventHandler<WindowEvents::CHARACTER_ARGS> WindowEvents::s_CharacterEventHandler = {};
	GraphicsEventHandler<WindowEvents::SCREEN_RESIZE_ARGS> WindowEvents::s_ScreenResizeEventHandler = {};
}