#pragma once
#include "GP2D/dllClause.h"
#include "Math/float4.h"

namespace GP2D::Window
{
	struct GP2D_API WindowProperties
	{
		int DefaultWidth;
		int DefaultHeight;
		bool ShouldStartFullScreen;
		const char* Title;
		Math::float4 BackgroundColor;
	};
}