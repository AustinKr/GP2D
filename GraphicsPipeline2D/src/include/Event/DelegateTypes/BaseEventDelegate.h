#pragma once
#include <functional>

namespace Event
{
	template<typename EventArguments, typename EventData>
	struct BaseEventDelegate
	{
	public:
		typedef std::function<void(EventArguments, EventData)> EVENT_CALLBACK;

		//// The function pointer
		//void(*p_Function)(EventArguments, EventData);
		EVENT_CALLBACK Function;

		// (optional) data that may be stored with this event instance.
		EventData ExtraData;

		inline BaseEventDelegate(EVENT_CALLBACK function, EventData data)//void (*pFunc)(EventArguments, EventData), EventData data)
		{
			//p_Function = pFunc;
			Function = function;
			ExtraData = data;
		}

		inline void Invoke(EventArguments arguments)
		{
			Function(arguments, ExtraData);
		}
	};
}