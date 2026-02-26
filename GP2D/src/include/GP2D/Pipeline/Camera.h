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

		inline Camera() : Origin({0,0}), ScaleFactor(1), m_ScaleRatio({1,1}), m_ScreenSize({0,0}), ScaleFlag(CAMERA_SCALE_HEIGHT)
		{
			/*nothing*/
		}

		// Resizes the camera scale based on the new screen size and camera flags
		inline void Resize(int newWidth, int newHeight)
		{
			m_ScreenSize = { newWidth, newHeight };

			switch(ScaleFlag)
			{
				case CAMERA_SCALE_STRETCH:
					m_ScaleRatio = { 1,1 };
					return;
				case CAMERA_SCALE_HEIGHT:
					m_ScaleRatio = { (float)m_ScreenSize.X / (float)m_ScreenSize.Y, 1 }; // Update width to match screen width
					return;
				case CAMERA_SCALE_WIDTH:
					m_ScaleRatio = { 1, (float)m_ScreenSize.Y / (float)m_ScreenSize.X }; // Update height to match screen height
					return;
			}
		}
		inline Math::Int2 GetScreenSize()
		{
			return m_ScreenSize;
		}
		// Returns the world size of this camera
		inline Math::Float2 GetScale()
		{
			return m_ScaleRatio * ScaleFactor;
		}

		inline Math::Float2 ViewportToWorld(Math::Float2 viewport, bool applyOffsets = true)
		{
			if (applyOffsets)
				viewport -= Math::Float2(.5, .5); // Center
			viewport *= GetScale() * (float)WORLD_UNITS; // Scale
			if (applyOffsets)
				viewport += Origin;			 // Camera origin

			return viewport;
		}
		inline Math::Float2 WorldToViewport(Math::Float2 worldPosition, bool applyOffsets = true)
		{
			if (applyOffsets)
				worldPosition -= Origin;					// Camera origin
			worldPosition /= (GetScale() * (float)WORLD_UNITS); // Scale
			if(applyOffsets)
				worldPosition += Math::Float2(.5, .5);			// Center
			
			return worldPosition;
		}

		inline Math::Float2 ScreenToViewport(Math::Int2 screen) const
		{
			return (Math::Float2)screen / (Math::Float2)m_ScreenSize;
		}
		inline Math::Float2 ViewportToScreen(Math::Float2 viewport) const
		{
			return viewport * (Math::Float2)m_ScreenSize;
		}

		static inline Math::Float2 ViewportToGL(Math::Float2 viewport)
		{
			return viewport * 2.0f - Math::Float2(1,1);
		}
		static inline Math::Float2 GLToViewport(Math::Float2 gl)
		{
			return (gl + Math::Float2(1, 1)) / 2.0f;
		}
	};
}