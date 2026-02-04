#pragma once
#include "GP2D/dllClause.h"
#include <functional>

namespace GP2D
{
	template <typename Arguments = void*>
	struct GP2D_API IGraphicsEventHandler
	{
		typedef unsigned long UID;

		virtual UID Subscribe(std::function<void(Arguments)> func) = 0;
		virtual void UnSubscribe(UID) = 0;
		virtual void Invoke(Arguments) = 0;
		virtual void Release() = 0;
	};
}