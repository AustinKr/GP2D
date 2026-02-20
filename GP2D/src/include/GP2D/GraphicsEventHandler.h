#pragma once
#include "GP2D/dllClause.h"
#include <unordered_map>
#include <functional>

namespace GP2D
{
	template <typename Arguments = void*>
	struct GP2D_API GraphicsEventHandler
	{
	public:
		typedef unsigned long UID;
		typedef std::function<void(Arguments)> FUNC_DELEGATE;

	private:
		std::unordered_map<UID, FUNC_DELEGATE> m_Events;
		UID m_Next;

	public:

		inline GraphicsEventHandler() : m_Events{}, m_Next(1)
		{

		}

		inline int GetCount()
		{
			return m_Events.GetCount();
		}
		inline UID Subscribe(FUNC_DELEGATE event)
		{
			m_Events.insert(std::make_pair(m_Next, event));
			return m_Next++;
		}
		inline void UnSubscribe(UID uid)
		{
			if (m_Events.contains(uid))
				m_Events.erase(uid);
		}
		inline void Invoke(Arguments args)
		{
			for (auto i : m_Events)
			{
				i.second(args);
			}
		}
	};
}