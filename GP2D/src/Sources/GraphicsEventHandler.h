#pragma once
#include "GP2D/IGraphicsEventHandler.h"
#include "Event/EventHandler.h"

namespace GP2D
{
	template <typename Arguments = void*>
	struct GraphicsEventHandler : IGraphicsEventHandler<Arguments>
	{
	private:
		typedef unsigned long UID;
		Event::EventHandler<void*, Arguments> m_Handler;

	public:

		inline GraphicsEventHandler() : m_Handler{}
		{
			
		}

		inline virtual UID Subscribe(std::function<void(Arguments)> func) override
		{
			return m_Handler.SubscribeEvent(
				Event::EventBaseDelegate<void*, Arguments>(
					[&](void*, Arguments args) {func(args); },
					nullptr));
		}
		inline virtual void UnSubscribe(UID uid) override
		{
			m_Handler.TryUnsubscribeEvent(uid);
		}
		inline virtual void Invoke(Arguments args) override
		{
			m_Handler.InvokeEvents(args);
		}
		inline virtual void Release() override
		{
			delete(this);
		}
	};
}