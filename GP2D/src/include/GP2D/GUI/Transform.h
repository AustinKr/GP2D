#pragma once
#include "GP2D/Pipeline/GraphicsTypes.h"
#include "GP2D/Math/vector2.h"
#include <utility>

namespace GP2D::GUI
{
	struct GP2D_API Transform
	{
		// 0-1 values that are percentages of how much space this takes up relative to the parent (does not need to be updated as it is the basis for global position)
		Math::Float2 LocalPosition;
		// 0-1 values that are percentages of how much space this takes up relative to the parent (does not need to be updated as it is the basis for global scale)
		Math::Float2 LocalScale;
		// TODO: This should maybe be world coordinates instead of screen
		// The global(screen coordinate) position of this element in pixels
		Math::Int2 GlobalPosition;
		// The global(screen coordinate) scale of this element in pixels
		Math::Int2 GlobalScale;

		inline Transform() : LocalPosition{}, LocalScale{}, GlobalPosition{}, GlobalScale{}
		{
			/*nothign*/
		}
		
		// Returns the global position and scale converted to local
		std::pair<Math::Float2, Math::Float2> ConvertGlobalToLocal(Pipeline::GP2D_UID parentUID);

		// Returns the local position and scale converted to global
		std::pair<Math::Int2, Math::Int2> ConvertLocalToGlobal(Pipeline::GP2D_UID parentUID);

	};
}