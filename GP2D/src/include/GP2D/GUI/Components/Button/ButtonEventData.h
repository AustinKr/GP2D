#pragma once
#include "GP2D/dllClause.h"

namespace GP2D::GUI::Components::Button
{
	struct GP2D_API ButtonEventData
	{
		// Determines how this button is interactable
		int ButtonFlags;

		// (Optional) Extra integer data
		int ExtraFlags;

		// (Optional) More extra data
		void* p_Extra;
	};
}