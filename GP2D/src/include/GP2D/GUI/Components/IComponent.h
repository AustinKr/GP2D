#pragma once
#include "GP2D/GUI/ComponentTags.h"
#include "GP2D/dllClause.h"
#include "GP2D/Pipeline/GraphicsTypes.h"

namespace GP2D::GUI::Components
{
	struct GP2D_API IComponent
	{
		virtual IComponent* Initialize(const Pipeline::GP2D_UID elementUID) = 0; // Initialize component (can also have a constructor)
		virtual void Release() = 0; // Release any stored data and itself
		virtual void SetActive(bool isActive) = 0; // Used to set the state any meshes, or other functionality associated with this component
		virtual ComponentTags GetTag() = 0;
	};
}