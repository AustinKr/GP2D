#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GUI/CoordinateFlags.h"
#include "GP2D/Math/vector2.h"

namespace GP2D::GUI
{
	struct GP2D_API Coordinate
	{
		// A decimal percentage(of parent pixels) or pixels
		Math::Float2 Offset;
		// How to interpret Offset. Whether Offset is 0 to 1, or 0 to frame buffer size
		bool IsLocalSpace;
		// How to align with offset
		int Flags;

		Coordinate();
		Coordinate(Math::Float2 offset, bool isLocalSpace = true, int flags = ALIGNMENT_LEFT | ALIGNMENT_BOTTOM);

		// Trys to apply the aspect ratio by width or height, configured by flags, using the given parent size. (only works with local coords)
		// Applies the offset based on the bounds, configured by the given alignment flags.
		// ratio: height / width used to scale the coordinate
		Math::Float2 Apply(float ratio, Math::Float2 bounds) const;
	};
}