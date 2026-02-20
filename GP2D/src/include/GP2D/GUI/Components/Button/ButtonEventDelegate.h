#pragma once
#include "GP2D/GUI/Components/Button/ButtonEventData.h"
#include "GP2D/GUI/Components/Button/ButtonEventFlags.h"
#include "GP2D/dllClause.h"
#include <functional>

namespace GP2D::GUI::Components::Button
{
	template<typename Arguments>
	struct GP2D_API ButtonEventDelegate
	{
		std::function<void(ButtonEventData, Arguments)> Func;
		ButtonEventData Data;

		inline ButtonEventDelegate(std::function<void(ButtonEventData, Arguments)> func, int extraFlags = 0, void* pExtra = nullptr, int flags = BUTTON_EVENT_MOUSE_1 | BUTTON_EVENT_MOUSE_DOWN)
		{
			Func = func;
			Data = { flags, extraFlags, pExtra };
		}

		inline void Invoke(Arguments args)
		{
			Func(Data, args);
		}
	};
}