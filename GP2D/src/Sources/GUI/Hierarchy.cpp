#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/Pipeline/Window/Window.h"
#include "GP2D/Pipeline/Window/WindowEvents.h"
#include "glFramework.h"
#include <algorithm>

namespace GP2D::GUI
{
	Hierarchy* Hierarchy::sp_ActiveInstance = nullptr;
	
	Hierarchy::Hierarchy() : m_ParentedElements{}, m_UnparentedElements{}
	{
		if (sp_ActiveInstance == nullptr)
			sp_ActiveInstance = this;

		Pipeline::Window::WindowEvents::s_ScreenResizeEventHandler.Subscribe(
			[&](Pipeline::Window::WindowEvents::SCREEN_RESIZE_ARGS args)
		{
			UpdateAllTransforms();
		});
	}
	void Hierarchy::Release()
	{
		EraseChildren(Pipeline::GP2D_NULL_UID);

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

	Element& Hierarchy::RegisterElement(Element&& rrElement, Pipeline::GP2D_UID parentUID)
	{
		// Insert the element into the root elements collection
		Pipeline::GP2D_UID identifier = rrElement.GetIdentifier();
		m_UnparentedElements.insert(std::make_pair(identifier, std::move(rrElement)));

		// Parent it
		if (parentUID != Pipeline::GP2D_NULL_UID)
			ParentElement(parentUID, identifier);
		
		return GetElement(identifier);
	}

	void Hierarchy::UnregisterElement(const Pipeline::GP2D_UID id)
	{
		Element& rElement = GetElement(id);
		Element& rParent = GetElement(rElement.ParentUID);

		// Try remove reference from parent
		const auto& iter = std::find(rParent.Children.begin(), rParent.Children.end(), id);
		if (iter != rParent.Children.end())
			rParent.Children.erase(iter); // erase from parent

		// Try erase from each collection
		if (m_ParentedElements.erase(id) == 0)
			m_UnparentedElements.erase(id);

		rElement.Release();
	}
	Element& Hierarchy::GetElement(const Pipeline::GP2D_UID id)
	{
		if (m_ParentedElements.contains(id))
			return m_ParentedElements.at(id);
		if (m_UnparentedElements.contains(id))
			return m_UnparentedElements.at(id);

		throw std::exception("out of range");
	}

	void Hierarchy::ParentElement(const Pipeline::GP2D_UID parent, const Pipeline::GP2D_UID child) 
	{
		// Try to unparent
		if (parent == Pipeline::GP2D_NULL_UID)
		{
			if (m_UnparentedElements.contains(child))
				return; // alerady been unparented

			// Insert into root elements
			Element elementCopy = m_ParentedElements.at(child);
			m_UnparentedElements.insert(std::make_pair(child, elementCopy));
			// Remove from parented elements
			m_ParentedElements.erase(child);
		}
		// Else, try insert into parented registry
		else
		{
			if (m_ParentedElements.contains(child))
				return; // alerady been parented

			// Insert into parented elements
			Element elementCopy = m_UnparentedElements.at(child);
			m_ParentedElements.insert(std::make_pair(child, elementCopy));
			// Remove from root elements
			m_UnparentedElements.erase(child);
		}

		// Get the child
		Element& rChild = GetElement(child); // (techniquely we already would know which collection it is in but this is more readable)

		// Try remove reference from old parent
		if (rChild.ParentUID != Pipeline::GP2D_NULL_UID)
		{
			Element& rOldParent = GetElement(rChild.ParentUID);

			const auto& iter = std::find(rOldParent.Children.begin(), rOldParent.Children.end(), child);
			if (iter != rOldParent.Children.end())
				rOldParent.Children.erase(iter); // erase from parent
		}

		// Update references to new parent
		GetElement(parent).Children.push_back(child);
		rChild.ParentUID = parent;
	}

	void Hierarchy::EraseChildren(const Pipeline::GP2D_UID rootElementID)
	{
		// Try erase all children
		if (rootElementID == Pipeline::GP2D_NULL_UID)
		{
			// Unregister all elements
			IterateUnordered([&](const Pipeline::GP2D_UID identifier) {

				Element& rElement = GetElement(identifier);
				rElement.Release();
				return true; // continue
			});

			// Erase from registries
			m_ParentedElements.clear();
			m_UnparentedElements.clear();
			return;
		}
		// Else, base iterations on the root element, since it is given
		Element& rRootElement = GetElement(rootElementID);
		
		// Unregister descendents
		IterateElementChildren(rRootElement, [&](Element& rElement)
		{
			// Unregister the element ( equivalent to but more efficient than UnregisterElement() )
			rElement.Release();
			m_ParentedElements.erase(rElement.GetIdentifier());
			return true;
		});

		// Clear all children references
		rRootElement.Children.clear();
	}

	void Hierarchy::UpdateAllTransforms()
	{
		IterateElementChildren({}, [&](Element& rElement) {
			rElement.UpdateTransform();
			return true; // continue
		});
	}

	bool Hierarchy::GetKeyState(int glfwKey)
	{
		if (Pipeline::Window::Window::GetKeyState(glfwKey) == GLFW_RELEASE)
			return false;
		// Key is pressed!

		// Get cursor
		double cursorX, cursorY;
		glfwGetCursorPos(Pipeline::Window::Window::sp_Window, &cursorX, &cursorY);

		// Iterate through all elements
		bool returnValue = true;
		IterateUnordered([&](const Pipeline::GP2D_UID identifier)
		{
			Element& rElement = GetElement(identifier);

			// Collision detection
			Transform transform = rElement.GetTransform();
			if ( // active and should affect
				rElement.GetActiveState() && rElement.ShouldAffectKeyState &&
				// collision detection
				cursorX > transform.ScreenPosition.X && cursorY > transform.ScreenPosition.Y &&
				cursorX < transform.ScreenPosition.X + transform.ScreenScale.X && cursorY < transform.ScreenPosition.Y + transform.ScreenScale.X)
			{ 
				// cursor is overlapping a gui element!
				returnValue = false; // Return false for GetKeyState
				return false; // break iteration
			}

			return true; // continue iteration
		});

		return returnValue;
	}

	void Hierarchy::IterateUnordered(std::function<bool(const Pipeline::GP2D_UID)> func)
	{
		// Go through unparented
		for (const auto& pair : m_UnparentedElements)
		{
			if (!func(pair.first))
				return;
		}
		// Go through parented
		for (const auto& pair : m_ParentedElements)
		{
			if (!func(pair.first))
				return;
		}
		
	}
	void Hierarchy::IterateElementChildren(std::optional<Element> rootElement, std::function<bool(Element&)> func)
	{
		// Iterate
		std::vector<Pipeline::GP2D_UID> elements;
		if (rootElement.has_value())	// Use given root element
			elements = rootElement.value().Children;
		else							// go through unparented elements first
			for (auto& pair : m_UnparentedElements)
			{
				// Append children of current element
				elements.insert(elements.end(), pair.second.Children.begin(), pair.second.Children.end());

				// Invoke
				func(pair.second);
			}

		// Iterate descendents
		for (int i = 0; i < elements.size(); i++)
		{
			// Get element
			Element& rCurrentElement = GetElement(elements[i]);
			
			// Append children of current element
			elements.insert(elements.end(), rCurrentElement.Children.begin(), rCurrentElement.Children.end());

			// Invoke
			func(rCurrentElement);
		}
	}
}