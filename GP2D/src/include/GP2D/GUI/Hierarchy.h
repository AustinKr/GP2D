#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GUI/Element.h"

#include <unordered_map>
#include <optional>

namespace GP2D::GUI
{
	// TODO: maybe use an acceleration structure if there gets to be a lot of elements
	class GP2D_API Hierarchy
	{
	public:
		typedef std::unordered_map<Pipeline::GP2D_UID, Element> COLLECTION;

		static Hierarchy* sp_ActiveInstance;

		// Initializes members and subscribes to window screen resize event
		Hierarchy();
		void Release();

		void GetParentedElements(COLLECTION::iterator *pOutBegin, COLLECTION::iterator* pOutEnd);
		void GetUnparentedElements(COLLECTION::iterator* pOutBegin, COLLECTION::iterator* pOutEnd);

		// Registers the element and automatically assigns its parent
		Element& RegisterElement(Element&& rrElement, Pipeline::GP2D_UID parentUID = Pipeline::GP2D_NULL_UID);
		// Removes the parent's reference to, removes from registry, and releases the element
		void UnregisterElement(const Pipeline::GP2D_UID id);
		Element& GetElement(const Pipeline::GP2D_UID id);

		// Parents the child to the parent (which also means that all its descedents are now also removed).
		// Returns the elemnt
		void ParentElement(const Pipeline::GP2D_UID parent, const Pipeline::GP2D_UID child);

		// Erases the children of the element
		// the id of a root element to iterate down and erase
		// TODO: cannot be null(with the current design)
		void EraseChildren(const Pipeline::GP2D_UID elementID);

		// Used when the screen resizes
		void UpdateAllTransforms();

		// TODO: Uses slow algorithim for gui collision detection
		// TODO: Could create a function for mouse inputs that goes through the GUISystem so that mouse clicks don't register over gui
	// used to check a key state, but will always return false if: the element is active, and the mouse is over an active gui element with the member ShouldAffectKeyState == true
		bool GetKeyState(int glfwKey);

		// Used to iterate through all elements from in random order (slightly more efficient than IterateElementChildren)
		// func returns whether to continue, or break entire iteration;
		void IterateUnordered(std::function<bool(const Pipeline::GP2D_UID)> func);
		// Used to iterate in order from top to bottom
		void IterateElementChildren(std::optional<Element> rootElement, std::function<bool(Element&)> func);

	private:
		// TODO: this originally contained all elements(they were pointers but now references) and the code must be updated
		// Contains all elements that have parents
		COLLECTION m_ParentedElements;
		// Root elements or elements that have no parent element
		COLLECTION m_UnparentedElements;
	};
}