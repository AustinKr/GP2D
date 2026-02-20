#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GUI/Transform.h"
#include "GP2D/GUI/Coordinate.h"
#include "GP2D/GUI/Components/IComponent.h"
#include "GP2D/GUI/ComponentTags.h"
#include "GP2D/GraphicsEventHandler.h"
#include "GP2D/Math/vector2.h"
#include <unordered_map>
#include <vector>

namespace GP2D::GUI
{
	struct GP2D_API Element
	{
	public:
		typedef unsigned long UID; // TODO: UID can be defined in types
	private:
		static const int MAX_PARENT_ELEMENTS;

		UID m_UIDNext;

		// This stores the position and scale and is always kept updated because every SetTransform operation will update it.
		Transform m_Transform;
		// first: tag; second: pointer to component memory
		std::unordered_map<ComponentTags, Components::IComponent*> m_Components;
		
		// Used to check whether the state needs to be changed when SetActiveState is called
		bool m_IsActive;

		// The UID used to register this element
		UID m_Identifier;
	public:
		GraphicsEventHandler<UID> TransformEventHandler;

		// Reference to the parent
		UID ParentUID;
		// References to the children
		std::vector<UID> Children;
		// Whether this should block a key press when the mouse overlaps this element's bounds
		bool ShouldAffectKeyState;

		// Generates an element with an identifier
		Element(UID parentUID = NULL, bool shouldAffectKeyState = true);

		// Returns a copy of the identifier
		UID GetIdentifier();

		void Release();

		Components::IComponent* RegisterComponent(Components::IComponent* pComponent);
		void UnregisterComponent(Components::IComponent* pComponent);
		
		Components::IComponent* GetComponent(ComponentTags tag);
		Element& SetTransform(Coordinate positionCoordinate, Coordinate scaleCoordinate);
		
		Transform GetTransform();
		void UpdateTransform();
		
		void SetActiveState(bool isActive);
		bool GetActiveState();

		// TODO: These are all the same function
		Math::Float2 ConvertGlobalToLocal(Math::Int2 globalCoord, bool applyOrigin = true);
		std::pair<Math::Float2, Math::Float2> ConvertGlobalToLocal(Math::Int2 globalPosition, Math::Int2 globalScale);

		Math::Int2 ConvertLocalToGlobal(Math::Float2 localCoord, bool applyOrigin = true);
		std::pair<Math::Int2, Math::Int2> ConvertLocalToGlobal(Math::Float2 localPosition, Math::Float2 localScale);
	};
}