#include "GP2D/Window/WindowEvents.h"
#include "GraphicsEventHandler.h"

namespace GP2D::Window
{
	IGraphicsEventHandler<WindowEvents::ERROR_ARGS>* WindowEvents::p_ErrorEventHandler;
	IGraphicsEventHandler<WindowEvents::KEY_STROKE_ARGS>* WindowEvents::p_KeyStrokeEventHandler;
	IGraphicsEventHandler<WindowEvents::MOUSE_BUTTON_ARGS>* WindowEvents::p_MouseButtonEventHandler;
	IGraphicsEventHandler<WindowEvents::CHARACTER_ARGS>* WindowEvents::p_CharacterEventHandler;
	IGraphicsEventHandler<WindowEvents::SCREEN_RESIZE_ARGS>* WindowEvents::p_ScreenResizeEventHandler;

	void WindowEvents::Initialize()
	{
		if (p_ErrorEventHandler != nullptr)
			throw std::exception("-error WindowEvents::Initialize() called twice!");

		p_ErrorEventHandler = new GraphicsEventHandler<ERROR_ARGS>();
		p_KeyStrokeEventHandler = new GraphicsEventHandler<KEY_STROKE_ARGS>();
		p_MouseButtonEventHandler = new GraphicsEventHandler<MOUSE_BUTTON_ARGS>();
		p_CharacterEventHandler = new GraphicsEventHandler<CHARACTER_ARGS>();
		p_ScreenResizeEventHandler = new GraphicsEventHandler<SCREEN_RESIZE_ARGS>();
	}

	void WindowEvents::Release()
	{
		p_ErrorEventHandler->Release();
		p_KeyStrokeEventHandler->Release();
		p_MouseButtonEventHandler->Release();
		p_CharacterEventHandler->Release();
		p_ScreenResizeEventHandler->Release();
	}
}