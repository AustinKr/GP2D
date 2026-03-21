#pragma once
#include "GP2D/GUI/Coordinate.h"

namespace GP2D::GUI
{
	Coordinate::Coordinate() : Offset{}, IsLocalSpace{}, Flags{}
	{

	}
	Coordinate::Coordinate(Math::Float2 offset, bool isLocalSpace, int flags) : Offset(offset), IsLocalSpace(isLocalSpace), Flags(flags)
	{

	}
	Math::Float2 Coordinate::Apply(float ratio, Math::Float2 bounds) const
	{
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
}