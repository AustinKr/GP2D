#pragma once
#include "Math/Math.h"

namespace GraphicsPipeline2D
{
	// Stores information needed to define a camera entity and helpful conversions
	struct GRAPHICSPIPELINE2D_API Camera
	{
	public:
		const int WORLD_UNITS = 1;
		Math::Vector2Int ScreenSize;

		// Middle of the camera
		Math::Vector2 Origin;
		// Scaling factor(total width and height across)
		Math::Vector2 Scale;

		inline Camera() : Origin({0,0}), Scale({1,1}), ScreenSize({0,0})
		{
			/*nothing*/
		}

		inline Math::Vector2 ViewportToWorld(Math::Vector2 viewport, bool applyOffsets = true)
		{
			if (applyOffsets)
				viewport -= Math::Vector2(.5, .5); // Center
			viewport *= Scale * WORLD_UNITS; // Scale
			if (applyOffsets)
				viewport += Origin;			 // Camera origin

			return viewport;
		}
		inline Math::Vector2 WorldToViewport(Math::Vector2 worldPosition, bool applyOffsets = true)
		{
			if (applyOffsets)
				worldPosition -= Origin;					// Camera origin
			worldPosition /= (Scale * double(WORLD_UNITS)); // Scale
			if(applyOffsets)
				worldPosition += Math::Vector2(.5, .5);			// Center
			
			return worldPosition;
		}

		inline Math::Vector2 ScreenToViewport(Math::Vector2Int screen)
		{
			return (Math::Vector2)screen / (Math::Vector2)ScreenSize;
		}
		inline Math::Vector2Int ViewportToScreen(Math::Vector2 viewport)
		{
			return viewport *ScreenSize;
		}
	};
}