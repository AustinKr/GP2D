#include "GP2D/GUI/Transform.h"
#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/Pipeline/GenericPipeline.h"

namespace GP2D::GUI
{
	std::pair<Math::Float2, Math::Float2> Transform::ConvertGlobalToLocal(Pipeline::GP2D_UID parentUID)
	{
		// Get either screen or parent for global(screen) coordinates to base transformations on
		Math::Int2 rootScale = Pipeline::GenericPipeline::s_ActiveCamera.ScreenSize;
		Math::Int2 rootOrigin = {};
		if (parentUID != GP2D_NULL_UID)
		{
			Element& rRootElement = Hierarchy::sp_ActiveInstance->GetElement(parentUID);
			rootScale = rRootElement.GetTransform().GlobalScale;
			rootOrigin = rRootElement.GetTransform().GlobalPosition;
		}

		return std::make_pair((Math::Float2)(GlobalPosition - rootOrigin) / (Math::Float2)rootScale, (Math::Float2)GlobalScale / (Math::Float2)rootScale);
	}
	std::pair<Math::Int2, Math::Int2> Transform::ConvertLocalToGlobal(Pipeline::GP2D_UID parentUID)
	{
		Math::Float2 rootScale = Pipeline::GenericPipeline::s_ActiveCamera.ScreenSize;
		Math::Int2 rootOrigin = {};
		if (parentUID != GP2D_NULL_UID)
		{
			Element& rRootElement = Hierarchy::sp_ActiveInstance->GetElement(parentUID);
			rootScale = rRootElement.GetTransform().GlobalScale;
			rootOrigin = rRootElement.GetTransform().GlobalPosition;
		}

		return std::make_pair(Math::Int2(LocalPosition * rootScale) + rootOrigin, Math::Int2(LocalScale * rootScale));
	}
}