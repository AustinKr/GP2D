#pragma once
#include "GP2D/Pipeline/GraphicsTypes.h"
#include "GP2D/dllClause.h"
#include <map>
#include <functional>

namespace GP2D::Pipeline
{
	template <typename Arguments = void*>
	struct GP2D_API GraphicsEventHandler
	{
	public:
		typedef std::function<void(Arguments)> FUNC_DELEGATE;

	private:
		std::map<GP2D_UID, FUNC_DELEGATE> m_Events;
		GP2D_UID m_Next;

	public:

		inline GraphicsEventHandler() : m_Events{}, m_Next(1)
		{

		}

		inline int GetCount()
		{
			return m_Events.GetCount();
		}
		inline GP2D_UID Subscribe(FUNC_DELEGATE event)
		{
			m_Events.insert(std::make_pair(m_Next, event));
			return m_Next++;
		}
		inline void UnSubscribe(GP2D_UID uid)
		{
			if (m_Events.contains(uid))
				m_Events.erase(uid);
		}
		// Iterates the events in the order they were subscribed
		inline void Invoke(Arguments args)
		{
			if (m_Events.empty())
				return;
			for (auto& i : m_Events)
			{
				i.second(args);
			}
		}
	};
}