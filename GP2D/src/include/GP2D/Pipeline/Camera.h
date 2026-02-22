#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Math/vector2.h"

namespace GP2D::Pipeline
{
	// TODO: Figure exactly out what viewport(open gl), world, and screen coords are
	// Stores information needed to define a camera entity and helpful conversions
	struct GP2D_API Camera
	{
	public:
		const int WORLD_UNITS = 1;
		Math::Int2 ScreenSize;

		// Middle of the camera
		Math::Float2 Origin;
		// Scaling factor(total width and height across)
		Math::Float2 Scale;

		inline Camera() : Origin({0,0}), Scale({1,1}), ScreenSize({0,0})
		{
			/*nothing*/
		}

		inline Math::Float2 ViewportToWorld(Math::Float2 viewport, bool applyOffsets = true)
		{
			if (applyOffsets)
				viewport -= Math::Float2(.5, .5); // Center
			viewport *= Scale * WORLD_UNITS; // Scale
			if (applyOffsets)
				viewport += Origin;			 // Camera origin

			return viewport;
		}
		inline Math::Float2 WorldToViewport(Math::Float2 worldPosition, bool applyOffsets = true)
		{
			if (applyOffsets)
				worldPosition -= Origin;					// Camera origin
			worldPosition /= (Scale * double(WORLD_UNITS)); // Scale
			if(applyOffsets)
				worldPosition += Math::Float2(.5, .5);			// Center
			
			return worldPosition;
		}

		inline Math::Float2 ScreenToViewport(Math::Int2 screen)
		{
			return (Math::Float2)screen / (Math::Float2)ScreenSize;
		}
		inline Math::Float2 ViewportToScreen(Math::Float2 viewport)
		{
			return viewport * ScreenSize;
		}
	};
}