#pragma once
#include "GP2D/Pipeline/GraphicsTypes.h"
#include "GP2D/GUI/Coordinate.h"
#include "GP2D/Math/vector2.h"
#include <optional>
#include <utility>

namespace GP2D::GUI
{
	struct GP2D_API Transform
	{
		// TODO: This or element should probably store the original coordinates and use its member to determine whether to update based on local or screen

		// Used to derive: local and screen, position 
		Coordinate Position;
		// Used to derive: local and screen, scale
		Coordinate Scale;

		// 0-1 values that are percentages of how much space this takes up relative to the parent
		Math::Float2 LocalPosition;
		// 0-1 values that are percentages of how much space this takes up relative to the parent
		Math::Float2 LocalScale;
		// The global(screen coordinate) position of this element in pixels
		Math::Int2 ScreenPosition;
		// The global(screen coordinate) scale of this element in pixels
		Math::Int2 ScreenScale;

		inline Transform(Coordinate position = {}, Coordinate scale = {}) :
			Position(position), Scale(scale),
			LocalPosition{}, LocalScale{}, ScreenPosition{}, ScreenScale{}
		{
			/*nothing*/
		}

		// Updates this transform's position or scale members using the coordinate
		void Update(std::optional<Transform> parent, Coordinate coordinate, bool usePosition);
		// Updates both position and scale
		void Update(std::optional<Transform> parent);

		// Returns the global position and scale converted to local
		std::pair<Math::Float2, Math::Float2> ConvertScreenToLocal(std::optional<Transform> parent);
		// Returns the local position and scale converted to global
		std::pair<Math::Int2, Math::Int2> ConvertLocalToScreen(std::optional<Transform> parent);

		void SetScreenToLocal(std::optional<Transform> parent, Math::Int2 newScreen, bool usePosition);
		void SetLocalToScreen(std::optional<Transform> parent, Math::Float2 newLocal, bool usePosition);

	};
}