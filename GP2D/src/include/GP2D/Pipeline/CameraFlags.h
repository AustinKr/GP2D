#pragma once

namespace GP2D::Pipeline
{
	enum CameraFlags
	{
		CAMERA_SCALE_STRETCH, // Stretches with the screen and does not try to keep an aspect ratio
		CAMERA_SCALE_HEIGHT, // Scales the world with the screen height
		CAMERA_SCALE_WIDTH, // Scales the world with the screen width
	};
}