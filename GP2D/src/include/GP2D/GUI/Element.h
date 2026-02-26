#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GUI/Transform.h"
#include "GP2D/GUI/Coordinate.h"
#include "GP2D/GUI/Components/IComponent.h"
#include "GP2D/GUI/ComponentTags.h"
#include "GP2D/Pipeline/GraphicsEventHandler.h"
#include <unordered_map>
#include <vector>

namespace GP2D::GUI
{
	struct GP2D_API Element
	{
	private:
		static const int MAX_PARENT_ELEMENTS;
		static Pipeline::GP2D_UID s_UIDNext;

		// This stores the position and scale and is always kept updated because every SetTransform operation will update it.
		Transform m_Transform;
		// first: tag; second: pointer to component memory
		std::unordered_map<ComponentTags, Components::IComponent*> m_Components;
		
		// Used to check whether the state needs to be changed when SetActiveState is called
		bool m_IsActive;

		// The UID used to register this element
		Pipeline::GP2D_UID m_Identifier;
	public:
		Pipeline::GraphicsEventHandler<Pipeline::GP2D_UID> TransformEventHandler;

		// Reference to the parent
		Pipeline::GP2D_UID ParentUID;
		// References to the children
		std::vector<Pipeline::GP2D_UID> Children;
		// Whether this should block a key press when the mouse overlaps this element's bounds
		bool ShouldAffectKeyState;

		// Generates an element with an identifier
		Element(Pipeline::GP2D_UID parentUID = NULL, bool shouldAffectKeyState = true);

		// Returns a copy of the identifier
		Pipeline::GP2D_UID GetIdentifier();

		void Release();

		// Registers and initializes the component
		Element& RegisterComponent(Components::IComponent* pComponent);
		void UnregisterComponent(Components::IComponent* pComponent);
		
		Components::IComponent* GetComponent(ComponentTags tag);
		Element& SetTransform(Coordinate positionCoordinate, Coordinate scaleCoordinate);
		
		Transform GetTransform();
		void UpdateTransform();
		
		void SetActiveState(bool isActive);
		bool GetActiveState();
	};
}