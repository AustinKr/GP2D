#pragma once
#include "GP2D/GUI/AlignmentFlags.h"
#include "GP2D/Math/vector2.h"

namespace GP2D::GUI
{
	struct Coordinate
	{
		// A decimal percentage(of parent pixels) or pixels
		Math::Float2 Offset;
		// How to interpret Offset. Whether Offset is 0 to 1, or 0 to frame buffer size
		bool IsLocalSpace;
		// How to align with offset
		int AlignmentFlags;

		inline Coordinate() : Offset{}, IsLocalSpace{}, AlignmentFlags{}
		{

		}
		inline Coordinate(Math::Float2 offset, bool isLocalSpace = true, int alignmentFlags = ALIGNMENT_LEFT | ALIGNMENT_BOTTOM) : Offset(offset), IsLocalSpace(isLocalSpace), AlignmentFlags(alignmentFlags)
		{

		}

		// Applies the offset based on the bounds, configured by the alignmentFlags
		// (Ignores IsLocalSpace)
		inline Math::Float2 ApplyAligmentFlags(Math::Float2 bounds)
		{
			if (AlignmentFlags & ALIGNMENT_RIGHT)
				Offset.X = bounds.X + Offset.X;
			else if (AlignmentFlags & ALIGNMENT_CENTER_HORIZONTAL)
				Offset.X = bounds.X / 2.0 + Offset.X;

			if (AlignmentFlags & ALIGNMENT_TOP)
				Offset.Y = bounds.Y + Offset.Y;
			else if (AlignmentFlags & ALIGNMENT_CENTER_VERTICAL)
				Offset.Y = bounds.Y / 2.0 + Offset.Y;

			return Offset;
		}
	};
}