#include "GP2D/GUI/Element.h"
#include "GP2D/Pipeline/GenericPipeline.h"
#include "GP2D/GUI/Components/SpriteComponent.h"
#include "GP2D/GUI/Hierarchy.h"

namespace GP2D::GUI
{
	const int Element::MAX_PARENT_ELEMENTS = 99;
	Pipeline::GP2D_UID Element::s_UIDNext = 1;

	Element::Element(bool shouldAffectKeyState) :
		m_Transform{},
		m_Components{},
		ParentUID(GP2D::Pipeline::GP2D_NULL_UID),
		Children{},
		m_IsActive(true),
		ShouldAffectKeyState(shouldAffectKeyState),
		TransformEventHandler{},
		m_Identifier(s_UIDNext++)
	{
	}
	
	Pipeline::GP2D_UID Element::GetIdentifier()
	{
		return m_Identifier;
	}

	void Element::Release()
	{
		// Release componenets
		for (auto pair : m_Components)
		{
			pair.second->Release();
		}
		m_Components.clear();
	}
	
	Element& Element::RegisterComponent(Components::IComponent* const pComponent)
	{
		m_Components.insert(std::make_pair(pComponent->GetTag(), pComponent->Initialize(m_Identifier)));
		return *this;
	}
	void Element::UnregisterComponent(Components::IComponent* const pComponent)
	{
		for (auto iter = m_Components.begin(); iter != m_Components.end(); iter++)
		{
			if (iter->second != pComponent)
				continue;

			// Release component
			iter->second->Release();
			m_Components.erase(iter);
			return;
		}
	}
	Components::IComponent* Element::GetComponent(ComponentTags tag)
	{
		if (!m_Components.contains(tag))
			return nullptr;
		return m_Components.at(tag);
	}
	Element& Element::SetTransform(Coordinate positionCoordinate, Coordinate scaleCoordinate)
	{
		m_Transform.Position = positionCoordinate;
		m_Transform.Scale = scaleCoordinate;

		UpdateTransform();
	
		// Iterate
		std::pair<Math::Float2, Math::Float2> conversionPair;
		Hierarchy::sp_ActiveInstance->IterateElementChildren(*this, [&](Element& rCurrentElement)
		{
			// Update transform information
			rCurrentElement.m_Transform.Update(Hierarchy::sp_ActiveInstance->GetElement(rCurrentElement.ParentUID).GetTransform());

			// Fire events for DESCENDENT element
			rCurrentElement.TransformEventHandler.Invoke(rCurrentElement.GetIdentifier());
			return true;
		});

		return *this;
	}
	Transform Element::GetTransform()
	{
		return m_Transform;
	}
	void Element::UpdateTransform()
	{
		m_Transform.Update(
			ParentUID != Pipeline::GP2D_NULL_UID ? std::optional(Hierarchy::sp_ActiveInstance->GetElement(ParentUID).GetTransform())
			: std::nullopt);

		// Fire events for THIS ROOT element
		TransformEventHandler.Invoke(m_Identifier);
	}
	void Element::SetActiveState(bool isActive)
	{
		if (isActive == m_IsActive)
			return;
		m_IsActive = isActive;

		// Set my components
		for (auto& pair : m_Components)
		{
			pair.second->SetActive(isActive);
		}

		// Set all descendents
		std::vector<Pipeline::GP2D_UID> elements = Children;
		for (int i = 0; i < elements.size(); i++)
		{
			// Get element
			Element& rCurrentElement = Hierarchy::sp_ActiveInstance->GetElement(elements[i]);
			
			// Set
			rCurrentElement.m_IsActive = isActive;
			// Set components
			for (auto& pair : rCurrentElement.m_Components)
			{
				pair.second->SetActive(isActive);
			}

			// Append children of current element
			elements.insert(elements.end(), rCurrentElement.Children.begin(), rCurrentElement.Children.end());
		}
	}
	bool Element::GetActiveState()
	{
		return m_IsActive;
	}
}