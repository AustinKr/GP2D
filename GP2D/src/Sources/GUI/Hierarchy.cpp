#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/Window/Window.h"
#include "glFramework.h"
#include <algorithm>

namespace GP2D::GUI
{
	const Hierarchy::UID Hierarchy::NULL_UID = NULL;
	Hierarchy* Hierarchy::sp_ActiveInstance = nullptr;
	
	Hierarchy::Hierarchy() : m_ParentedElements{}, m_UnparentedElements{}
	{
		if (sp_ActiveInstance == nullptr)
			sp_ActiveInstance = this;
	}
	void Hierarchy::Release()
	{
		Iterate([&](const UID identifier) {

			Element& rElement = GetElement(identifier);
			rElement.Release();
			return true; // continue
		});

		m_ParentedElements.clear();
		m_UnparentedElements.clear();

		if (sp_ActiveInstance == this)
			sp_ActiveInstance = nullptr;
		delete(this);
	}

	void Hierarchy::GetParentedElements(COLLECTION::iterator* pOutBegin, COLLECTION::iterator* pOutEnd)
	{
		*pOutBegin = m_ParentedElements.begin();
		*pOutEnd = m_ParentedElements.end();
	}

	void Hierarchy::GetUnparentedElements(COLLECTION::iterator* pOutBegin, COLLECTION::iterator* pOutEnd)
	{
		*pOutBegin = m_UnparentedElements.begin();
		*pOutEnd = m_UnparentedElements.end();
	}

	Element& Hierarchy::RegisterElement(Element&& rrElement)
	{
		// Insert the element into the root elements collection
		UID identifier = rrElement.GetIdentifier();
		m_UnparentedElements.insert(std::make_pair(identifier, std::move(rrElement)));
		
		// Parent it
		Element& rElement = GetElement(identifier);
		Hierarchy::sp_ActiveInstance->ParentElement(rElement.ParentUID, identifier);
		
		return rElement;
	}

	void Hierarchy::UnregisterElement(UID id)
	{
		m_ParentedElements.erase(id);
		m_UnparentedElements.erase(id);

		// TODO: prob unparent too
	}
	Element& Hierarchy::GetElement(UID id)
	{
		if (m_ParentedElements.contains(id))
			return m_ParentedElements.at(id);
		if (m_UnparentedElements.contains(id))
			return m_UnparentedElements.at(id);

		throw std::exception("out of range");
	}

	void Hierarchy::ParentElement(UID parent, UID child)
	{
		// Try to unparent
		if (parent == NULL)
		{
			if (m_UnparentedElements.contains(child))
				return; // alerady been unparented

			// Insert into root elements
			m_UnparentedElements.insert(std::make_pair(child, std::move(m_ParentedElements.at(child))));
			// Remove from parented elements
			m_ParentedElements.erase(child);
		}
		// Else, try insert into parented registry
		else
		{
			if (m_ParentedElements.contains(child))
				return; // alerady been parented

			// Insert into parented elements
			m_ParentedElements.insert(std::make_pair(child, std::move(m_UnparentedElements.at(child))));
			// Remove from root elements
			m_UnparentedElements.erase(child);
		}

		Element& rChild = GetElement(child);
		Element& rOldParent = GetElement(rChild.ParentUID);

		// Try remove reference from old parent
		const auto& iter = std::find(rOldParent.Children.begin(), rOldParent.Children.end(), child);
		if (iter != rOldParent.Children.end())
			rOldParent.Children.erase(iter); // erase from parent

		// Update reference to new parent
		rChild.ParentUID = parent;
	}

	// TODO: Examine erase functions
	void Hierarchy::EraseElement(UID elementID)
	{
		Element& rElement = GetElement(elementID);
		
		// Erase from parent and appropriate registry
		if (rElement.ParentUID != NULL) // or registry contains it
		{
			Element& rParent = GetElement(rElement.ParentUID);
			const auto& iter = std::find(rParent.Children.begin(), rParent.Children.end(), elementID);
			if (iter != rParent.Children.end())
				rParent.Children.erase(iter); // erase from parent
			m_ParentedElements.erase(elementID); // erase from registry
		}
		else if (m_UnparentedElements.contains(elementID))
				m_UnparentedElements.erase(elementID); // erase from registry

		rElement.Release();

		// TODO: Doesn't address children
	}
	void Hierarchy::EraseChildren(UID rootElementID)
	{
		// The root element
		Element& rRootElement = GetElement(rootElementID);

		// Iterate
		UID childID;
		std::vector<UID> elements = rRootElement.Children;
		for (int i = 0; i < elements.size(); i++)
		{
			childID = elements[i];
			Element& rChild = GetElement(childID);
			// Add its children
			if (rChild.Children.size() > 0)
				elements.insert(elements.end(), rChild.Children.begin(), rChild.Children.end());
			
			// Release the element
			rChild.Release();
			m_ParentedElements.erase(childID);
		}
		rRootElement.Children.clear();
	}

	void Hierarchy::UpdateAllTransforms()
	{
		Iterate([&](const UID identifier) {

			Element& rElement = GetElement(identifier);
			rElement.UpdateTransform();
			return true; // continue
		});
	}

	bool Hierarchy::GetKeyState(int glfwKey)
	{
		if (Window::Window::GetKeyState(glfwKey) == GLFW_RELEASE)
			return false;
		// Key is pressed!

		// Get cursor
		double cursorX, cursorY;
		glfwGetCursorPos(Window::Window::sp_Window, &cursorX, &cursorY);

		// Iterate through all elements
		bool returnValue = true;
		Iterate([&](const UID identifier)
		{
			Element& rElement = GetElement(identifier);

			// Collision detection
			Transform transform = rElement.GetTransform();
			if ( // active and should affect
				rElement.GetActiveState() && rElement.ShouldAffectKeyState &&
				// collision detection
				cursorX > transform.GlobalPosition.X && cursorY > transform.GlobalPosition.Y &&
				cursorX < transform.GlobalPosition.X + transform.GlobalScale.X && cursorY < transform.GlobalPosition.Y + transform.GlobalScale.X)
			{ 
				// cursor is overlapping a gui element!
				returnValue = false; // Return false for GetKeyState
				return false; // break iteration
			}

			return true; // continue iteration
		});

		return returnValue;
	}

	void Hierarchy::Iterate(std::function<bool(const UID)> func)
	{
		// Go through parented
		for (const auto& pair : m_ParentedElements)
		{
			if (!func(pair.first))
				return;
		}
		// Go through unparented
		for (const auto& pair : m_UnparentedElements)
		{
			if (!func(pair.first))
				return;
		}
	}
	void Hierarchy::IterateElementChildren(Element& rRootElement, std::function<bool(Element&)> func)
	{
		// Iterate
		std::vector<UID> elements = rRootElement.Children;
		for (int i = 0; i < elements.size(); i++)
		{
			// Get element
			Element& rCurrentElement = Hierarchy::sp_ActiveInstance->GetElement(elements[i]);

			// Invoke
			func(rCurrentElement);

			// Append children of current element
			elements.insert(elements.end(), rCurrentElement.Children.begin(), rCurrentElement.Children.end());
		}
	}
}