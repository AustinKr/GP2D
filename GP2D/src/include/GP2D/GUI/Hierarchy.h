#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GUI/Element.h"

#include <unordered_map>

namespace GP2D::GUI
{
	// TODO: maybe use an acceleration structure if there gets to be a lot of elements
	class GP2D_API Hierarchy
	{
	public:
		typedef unsigned long UID;
		typedef std::unordered_map<UID, Element> COLLECTION;

		static const UID NULL_UID;

		static Hierarchy* sp_ActiveInstance;

		Hierarchy();
		void Release();

		void GetParentedElements(COLLECTION::iterator *pOutBegin, COLLECTION::iterator* pOutEnd);
		void GetUnparentedElements(COLLECTION::iterator* pOutBegin, COLLECTION::iterator* pOutEnd);

		// Registers the element and automatically assigns its parent
		Element& RegisterElement(Element&& rrElement);

		void UnregisterElement(UID id);
		Element& GetElement(UID id);

		// Parents the child to the parent (which also means that all its descedents are now also removed).
		// Returns the elemnt
		void ParentElement(UID parent, UID child);

		void EraseElement(UID elementID);
		// Erases the children of the element
		// the id of a root element to iterate down and erase
		// TODO: cannot be null(with the current design)
		void EraseChildren(UID elementID);

		// Used when the screen resizes
		void UpdateAllTransforms();

		// TODO: Uses slow algorithim for gui collision detection
		// TODO: Could create a function for mouse inputs that goes through the GUISystem so that mouse clicks don't register over gui
	// used to check a key state, but will always return false if: the element is active, and the mouse is over an active gui element with the member ShouldAffectKeyState == true
		bool GetKeyState(int glfwKey);

		// Used to iterate through all elements
		// func returns whether to continue, or break entire iteration;
		void Iterate(std::function<bool(const UID)> func);
		static void IterateElementChildren(Element& rRootElement, std::function<bool(Element&)> func);

	private:
		// TODO: this originally contained all elements(they were pointers but now references) and the code must be updated
		// Contains all elements that have parents
		COLLECTION m_ParentedElements;
		// Root elements or elements that have no parent element
		COLLECTION m_UnparentedElements;
	};
}