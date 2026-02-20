#pragma once
#include "GP2D/GUI/ComponentTags.h"
#include "GP2D/dllClause.h"

namespace GP2D::GUI::Components
{
	struct GP2D_API IComponent
	{
		virtual ComponentTags GetTag() = 0;
		// TODO: Have components have a virtual SetActive()
		virtual IComponent* Initialize(unsigned long elementUID) = 0; // Initialize component (can also have a constructor)
		virtual void Release() = 0; // Release any stored data and itself
	};
}