#pragma once
#include "GP2D/GUI/Components/Button/ButtonEventDelegate.h"
#include "GP2D/Pipeline/Window/Window.h"
#include "GP2D/Pipeline/GraphicsTypes.h"
#include <unordered_map>

namespace GP2D::GUI::Components::Button
{
	// A wrapper on my Event library
	template <typename Arguments = void*>
	struct ButtonEventHandler
	{
	private:
		std::unordered_map<Pipeline::GP2D_UID, ButtonEventDelegate<Arguments>> m_Events;

		Pipeline::GP2D_UID m_Next;

	public:

		inline ButtonEventHandler() : m_Events{}, m_Next(1)
		{

		}

		inline int GetCount()
		{
			return m_Events.size();
		}
		inline Pipeline::GP2D_UID Subscribe(ButtonEventDelegate<Arguments> event)
		{
			m_Events.insert(std::make_pair(m_Next, event));
			return m_Next++;
		}
		inline void UnSubscribe(Pipeline::GP2D_UID uid)
		{
			if (m_Events.contains(uid))
				m_Events.erase(uid);
		}
		inline void Invoke(Arguments args)
		{
			for (auto i : m_Events)
			{
				// Parse flags
				int flags = i.second.Data.ButtonFlags, key = -1;

				/*if(flags & BUTTON_EVENT_ORIGINATE_IN_BOUNDS && !originateInBounds)
					return;*/

				if (flags & BUTTON_EVENT_MOUSE_1)
					key = Pipeline::GP2D_MOUSE_BUTTON_1;
				else if (flags & BUTTON_EVENT_MOUSE_2)
					key = Pipeline::GP2D_MOUSE_BUTTON_2;
				else if (flags & BUTTON_EVENT_MOUSE_3)
					key = Pipeline::GP2D_MOUSE_BUTTON_3;
				else
				{
					fprintf(stderr, "Button Event flags missing mouse button bit!");
					throw std::exception();
					return;
				}

				if (flags & BUTTON_EVENT_MOUSE_DOWN && Pipeline::Window::Window::GetKeyState(key) != Pipeline::GP2D_PRESS)
					return;
				else if (flags & BUTTON_EVENT_MOUSE_UP && Pipeline::Window::Window::GetKeyState(key) != Pipeline::GP2D_RELEASE)
					return;
				i.second.Invoke(args);
			}
		}
		inline void Release()
		{
			m_Events.clear();
			delete(this);
		}
	};
}