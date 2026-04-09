#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Pipeline/CameraFlags.h"
#include "GP2D/Math/vector2.h"

namespace GP2D::Pipeline
{
	
	/*
	Stores information needed to define a camera entity and helpful conversions
	
	- Coordinates explanation -
	Screen 0 to size of window frame buffer
	Viewport 0 to 1 across the camera view/window frame buffer
	World -.5 to .5 * WORLD_UNITS across the whole screen and beyond
	GLCoordinates -1 to 1
	*/
	struct GP2D_API Camera
	{
	private:
		Math::Float2 m_ScaleRatio;
		// The size of the window frame buffer
		Math::Int2 m_ScreenSize;
		
	public:
		const int WORLD_UNITS = 1;

		// Middle of the camera in world units
		Math::Float2 Origin;
		// Scaling factor(total width and height across) in world units
		float ScaleFactor;
		CameraFlags ScaleFlag;

		Camera();

		Math::Float2 GetMouseWorld();

		// Resizes the camera scale based on the new screen size and camera flags
		void Resize(int newWidth, int newHeight);
		Math::Int2 GetScreenSize();
		// Returns the world size of this camera
		Math::Float2 GetScale();

		Math::Float2 ViewportToWorld(Math::Float2 viewport, bool applyOffsets = true);
		Math::Float2 WorldToViewport(Math::Float2 worldPosition, bool applyOffsets = true);

		Math::Float2 ScreenToViewport(Math::Int2 screen) const;
		Math::Float2 ViewportToScreen(Math::Float2 viewport) const;

		static Math::Float2 ViewportToGL(Math::Float2 viewport);
		static Math::Float2 GLToViewport(Math::Float2 gl);
	};
}