#include "GP2D/GUI/Components/Button/ButtonComponent.h"
#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/Window/WindowEvents.h"
#include "GP2D/GenericPipeline.h"

#include "glFramework.h"

namespace GP2D::GUI::Components::Button
{

	ButtonComponent::ButtonComponent() : ButtonEventHandler{}
	{
	}

	ComponentTags ButtonComponent::GetTag()
	{
		return ComponentTags::COMPONENT_TAG_BUTTON;
	}

	IComponent* ButtonComponent::Initialize(unsigned long elementUID)
	{
		// Subscribe event
		Window::WindowEvents::s_MouseButtonEventHandler.Subscribe([&](Window::WindowEvents::MOUSE_BUTTON_ARGS args) { OnMouseButton(args, elementUID); });
		return this;
	}
	void ButtonComponent::Release()
	{
		delete(this);
	}

	void ButtonComponent::OnMouseButton(Window::WindowEvents::MOUSE_BUTTON_ARGS args, unsigned long elementUID)
	{
		// Mouse button change!

		Element& rElement = Hierarchy::sp_ActiveInstance->GetElement(elementUID);

		if (!rElement.GetActiveState() || ButtonEventHandler.GetCount() == 0)
			return;

		// Get element transform
		Transform transform = rElement.GetTransform();
		
		// Get mouse position
		double mouseX, mouseY;
		glfwGetCursorPos(args, &mouseX, &mouseY);
		mouseY = GenericPipeline::s_ActiveCamera.ScreenSize.Y - mouseY; // Invert

		// Test whether in bounds
		if (mouseX < transform.GlobalPosition.X || mouseY < transform.GlobalPosition.Y ||
			mouseX >= transform.GlobalPosition.X + transform.GlobalScale.X || mouseY >= transform.GlobalPosition.Y + transform.GlobalScale.Y)
			return;

		// Invoke button events
		ButtonEventHandler.Invoke(args);
	}
}