#include "GP2D/GUI/Transform.h"
#include "GP2D/Pipeline/GenericPipeline.h"

namespace GP2D::GUI
{
	Transform::Transform(Coordinate position, Coordinate scale) :
		Position(position), Scale(scale),
		LocalPosition{}, LocalScale{}, ScreenPosition{}, ScreenScale{}
	{
		/*nothing*/
	}
	void Transform::Update(std::optional<Transform> parent, Coordinate coordinate, bool usePosition)
	{
		Math::Int2 parentSize =
			parent.has_value() ? parent.value().ScreenScale
			: Pipeline::GenericPipeline::s_ActiveCamera.GetScreenSize();

		if (coordinate.IsLocalSpace)
		{
			// Percentage of parent (0 to 1)

			// Apply alignment
			Math::Float2 aligned = coordinate.Apply((float)parentSize.Y / parentSize.X, { 1,1 });
			// Set values
			SetLocalToScreen(parent, aligned, usePosition);
			return;
		}
		// Else, not percentage of parent. In pixels (0 to frame buffer size)

		Math::Int2 parentOrigin =
			parent.has_value() ? (Math::Float2)parent.value().ScreenPosition // Use parent origin
			: Math::Float2{};												 // Else use screen orign (0,0

		// Apply alignment
		Math::Float2 aligned = coordinate.Apply(0, parentSize);

		SetScreenToLocal(parent, aligned + (usePosition ? parentOrigin : Math::Int2{}), usePosition);
	}
	void Transform::Update(std::optional<Transform> parent)
	{
		Update(parent, Position, true);
		Update(parent, Scale, false);
	}

	std::pair<Math::Float2, Math::Float2> Transform::ConvertScreenToLocal(std::optional<Transform> parent)
	{
		// Get either screen or parent for global(screen) coordinates to base transformations on
		Math::Int2 rootScale = Pipeline::GenericPipeline::s_ActiveCamera.GetScreenSize();
		Math::Int2 rootOrigin = {};
		if (parent.has_value())
		{
			rootScale = parent.value().ScreenScale;
			rootOrigin = parent.value().ScreenPosition;
		}

		return std::make_pair(
			(Math::Float2)(ScreenPosition - rootOrigin) / (Math::Float2)rootScale, 
			(Math::Float2)ScreenScale / (Math::Float2)rootScale);
	}
	std::pair<Math::Int2, Math::Int2> Transform::ConvertLocalToScreen(std::optional<Transform> parent)
	{
		Math::Float2 rootScale = Pipeline::GenericPipeline::s_ActiveCamera.GetScreenSize();
		Math::Int2 rootOrigin = {};
		if (parent.has_value())
		{
			rootScale = parent.value().ScreenScale;
			rootOrigin = parent.value().ScreenPosition;
		}

		return std::make_pair(
			Math::Int2(LocalPosition * rootScale) + rootOrigin,
			Math::Int2(LocalScale * rootScale));
	}

	void Transform::SetScreenToLocal(std::optional<Transform> parent, Math::Int2 newScreen, bool usePosition)
	{
		if (usePosition)
		{
			ScreenPosition = newScreen;
			LocalPosition = ConvertScreenToLocal(parent).first;
			return;
		}

		ScreenScale = newScreen;
		LocalScale = ConvertScreenToLocal(parent).second;
	}
	void Transform::SetLocalToScreen(std::optional<Transform> parent, Math::Float2 newLocal, bool usePosition)
	{
		if (usePosition)
		{
			LocalPosition = newLocal;
			ScreenPosition = ConvertLocalToScreen(parent).first;
			return;
		}

		LocalScale = newLocal;
		ScreenScale = ConvertLocalToScreen(parent).second;
		return;
	}
}