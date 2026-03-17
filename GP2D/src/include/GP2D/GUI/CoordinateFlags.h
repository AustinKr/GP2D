#pragma once
namespace GP2D::GUI
{
	// Must combine a horizontal flag with a vertical
	// Optionally use aspect ratio
	enum CoordinateFlags
	{
		ALIGNMENT_LEFT = 0b1, // Horizontal
		ALIGNMENT_CENTER_HORIZONTAL = 0b10, // Horizontal
		ALIGNMENT_RIGHT = 0b100, // Horizontal

		ALIGNMENT_BOTTOM = 0b1000, // Vertical
		ALIGNMENT_CENTER_VERTICAL = 0b10000, // Vertical
		ALIGNMENT_TOP = 0b100000, // Vertical

		ASPECT_RATIO_WIDTH = 0b1000000, // (only use with local coords) Scales the Y by the X * parent's screen width/height
		ASPECT_RATIO_HEIGHT = 0b10000000, // (only use with local coords) Scales the X by the Y * parent's screen height/width
	};
}