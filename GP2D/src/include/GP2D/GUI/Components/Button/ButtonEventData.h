#pragma once

namespace GP2D::GUI::Components::Button
{
	struct ButtonEventData
	{
		// Determines how this button is interactable
		int ButtonFlags;

		// (Optional) Extra integer data
		int ExtraFlags;

		// (Optional) More extra data
		void* p_Extra;
	};
}