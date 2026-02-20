#pragma once
#include "GP2D/Math/vector2.h"

namespace GP2D::GUI
{
	struct GP2D_API Transform
	{
		// 0-1 values that are percentages of how much space this takes up relative to the parent (does not need to be updated as it is the basis for global position)
		Math::Float2 LocalPosition;
		// 0-1 values that are percentages of how much space this takes up relative to the parent (does not need to be updated as it is the basis for global scale)
		Math::Float2 LocalScale;
		// The global(screen coordinate) position of this element in pixels
		Math::Int2 GlobalPosition;
		// The global(screen coordinate) scale of this element in pixels
		Math::Int2 GlobalScale;

		inline Transform() : LocalPosition{}, LocalScale{}, GlobalPosition{}, GlobalScale{}
		{
			/*nothign*/
		}
	};
}