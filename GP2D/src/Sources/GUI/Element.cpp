#include "GP2D/GUI/Element.h"
#include "GP2D/GenericPipeline.h"
#include "GP2D/GUI/Components/SpriteComponent.h"
#include "GP2D/GUI/Hierarchy.h"

namespace GP2D::GUI
{
	const int Element::MAX_PARENT_ELEMENTS = 99;
	
	Element::Element(UID parentUID, bool shouldAffectKeyState) :
		m_UIDNext(1),
		m_Transform{},
		m_Components{},
		ParentUID(parentUID),
		Children{},
		m_IsActive(true),
		ShouldAffectKeyState(shouldAffectKeyState),
		TransformEventHandler{},
		m_Identifier(m_UIDNext++)
	{
	}
	
	Element::UID Element::GetIdentifier()
	{
		return m_Identifier;
	}

	void Element::Release()
	{
		// Release componenets
		for (auto pComp : m_Components)
		{
			delete(pComp.second);
		}
		m_Components.clear();
	}
	
	Components::IComponent* Element::RegisterComponent(Components::IComponent* pComponent)
	{
		m_Components.insert(std::make_pair(pComponent->GetTag(), pComponent->Initialize(m_Identifier)));
		return pComponent;
	}
	void Element::UnregisterComponent(Components::IComponent* pComponent)
	{
		for (auto iter = m_Components.begin(); iter != m_Components.end(); iter++)
		{
			// Release component
			iter->second->Release();
			m_Components.erase(iter);
			return;
		}
	}
	Components::IComponent* Element::GetComponent(ComponentTags tag)
	{
		return m_Components[tag];
	}
	Element& Element::SetTransform(Coordinate positionCoordinate, Coordinate scaleCoordinate)
	{
		// Get aligned coordinates
		Math::Int2 screenSize = GenericPipeline::s_ActiveCamera.ScreenSize;
		Math::Float2 alignedPosition = positionCoordinate.ApplyAligmentFlags(positionCoordinate.IsLocalSpace ? Math::Float2(1, 1) : (Math::Float2)screenSize);
		Math::Float2 alignedScale = scaleCoordinate.ApplyAligmentFlags(scaleCoordinate.IsLocalSpace ? Math::Float2(1, 1) : (Math::Float2)screenSize);

		// Assign to corresponding coordinates
		if (positionCoordinate.IsLocalSpace) // assign local, then convert and assign to global
		{
			m_Transform.LocalPosition = alignedPosition;
			m_Transform.GlobalPosition = m_Transform.ConvertLocalToGlobal(ParentUID).first;
		}
		else
		{
			m_Transform.GlobalPosition = alignedPosition;
			m_Transform.LocalPosition = m_Transform.ConvertGlobalToLocal(ParentUID).first;
		}
		if (scaleCoordinate.IsLocalSpace) // assign global, then convert and assign to local
		{
			m_Transform.LocalScale = alignedScale;
			m_Transform.GlobalScale = m_Transform.ConvertLocalToGlobal(ParentUID).second;
		}
		else
		{
			m_Transform.GlobalScale = alignedScale;
			m_Transform.LocalScale = m_Transform.ConvertGlobalToLocal(ParentUID).second;
		}

		// Iterate
		std::pair<Math::Float2, Math::Float2> conversionPair;
		Hierarchy::IterateElementChildren(*this, [&](Element& rCurrentElement)
		{
			// Update transform information
			conversionPair = rCurrentElement.GetTransform().ConvertLocalToGlobal(rCurrentElement.ParentUID);
			rCurrentElement.m_Transform.GlobalPosition = conversionPair.first;
			rCurrentElement.m_Transform.GlobalScale = conversionPair.second;
			// Fire events for DESCENDENT element
			rCurrentElement.TransformEventHandler.Invoke(rCurrentElement.GetIdentifier());
			return true;
		});

		// Fire events for THIS ROOT element
		TransformEventHandler.Invoke(m_Identifier);

		return *this;
	}
	Transform Element::GetTransform()
	{
		return m_Transform;
	}
	void Element::UpdateTransform()
	{
		SetTransform({ m_Transform.LocalPosition, true }, { m_Transform.LocalScale, true });
	}
	void Element::SetActiveState(bool isActive)
	{
		if (isActive == m_IsActive)
			return;
		m_IsActive = isActive;

		std::vector<UID> elements = Children;
		for (int i = 0; i < elements.size(); i++)
		{
			// Get element
			Element& rCurrentElement = Hierarchy::sp_ActiveInstance->GetElement(elements[i]);
			// Set
			rCurrentElement.m_IsActive = isActive;
			// TODO: Have components have a virtual SetActive()
			Components::SpriteComponent* pSpriteComp = (Components::SpriteComponent*)rCurrentElement.GetComponent(ComponentTags::COMPONENT_TAG_SPRITE);
			if (pSpriteComp != nullptr)
				pSpriteComp->p_Mesh->IsActive = isActive;

			// Append children of current element
			elements.insert(elements.end(), rCurrentElement.Children.begin(), rCurrentElement.Children.end());
		}
	}
	bool Element::GetActiveState()
	{
		return m_IsActive;
	}
}