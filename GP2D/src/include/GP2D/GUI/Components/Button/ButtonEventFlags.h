#pragma once
namespace GP2D::GUI::Components::Button
{
	// Combine State, Number, and Other(optional)
	enum ButtonEventFlag
	{
		//TODO: Rename to GP2D_(...)
		BUTTON_EVENT_MOUSE_DOWN = 1, // State
		BUTTON_EVENT_MOUSE_UP = 2, // State
		BUTTON_EVENT_MOUSE_CLICKED = 4,// State

		BUTTON_EVENT_MOUSE_1 = 8,// Number
		BUTTON_EVENT_MOUSE_2 = 16,// Number
		BUTTON_EVENT_MOUSE_3 = 32,// Number

		BUTTON_EVENT_ORIGINATE_IN_BOUNDS = 64, // Other
	};
}