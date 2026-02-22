#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Math/Float4.h"

namespace GP2D::Pipeline::Window
{
	struct GP2D_API WindowProperties
	{
		int DefaultWidth;
		int DefaultHeight;
		bool ShouldStartFullScreen;
		const char* Title;
		Math::Float4 BackgroundColor;
	};
}