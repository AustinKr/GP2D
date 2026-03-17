#pragma once
#include "GP2D/GUI/CoordinateFlags.h"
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
		int Flags;

		inline Coordinate() : Offset{}, IsLocalSpace{}, Flags{}
		{

		}
		inline Coordinate(Math::Float2 offset, bool isLocalSpace = true, int flags = ALIGNMENT_LEFT | ALIGNMENT_BOTTOM) : Offset(offset), IsLocalSpace(isLocalSpace), Flags(flags)
		{

		}

		// Trys to apply the aspect ratio by width or height, configured by flags, using the given parent size. (only works with local coords)
		// Applies the offset based on the bounds, configured by the given alignment flags.
		// ratio: height / width used to scale the coordinate
		inline Math::Float2 Apply(float ratio, Math::Float2 bounds) const
		{
			// TODO: use switch statement

			Math::Float2 offset = Offset;

			// try apply aspect ratio
			if (IsLocalSpace)
			{
				if (Flags & ASPECT_RATIO_WIDTH)
					offset.Y *= offset.X / ratio;
				else if (Flags & ASPECT_RATIO_HEIGHT)
					offset.X *= offset.Y * ratio;
			}

			// apply alignment
			if (Flags & ALIGNMENT_RIGHT)
				offset.X = bounds.X + offset.X;
			else if (Flags & ALIGNMENT_CENTER_HORIZONTAL)
				offset.X = bounds.X / 2.0 + offset.X;
			
			if (Flags & ALIGNMENT_TOP)
				offset.Y = bounds.Y + offset.Y;
			else if (Flags & ALIGNMENT_CENTER_VERTICAL)
				offset.Y = bounds.Y / 2.0 + offset.Y;

			return offset;
		}
	};
}