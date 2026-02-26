#include "GP2D/GUI/Components/Button/ButtonComponent.h"
#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/Pipeline/Window/WindowEvents.h"
#include "GP2D/Pipeline/GenericPipeline.h"

#include "glFramework.h"

namespace GP2D::GUI::Components::Button
{

	ButtonComponent::ButtonComponent() : ButtonEventHandler{}
	{
	}

	IComponent* ButtonComponent::Initialize(const Pipeline::GP2D_UID elementUID)
	{
		m_ElementUID = elementUID;

		// Subscribe event
		Pipeline::Window::WindowEvents::s_MouseButtonEventHandler.Subscribe(
			[&](Pipeline::Window::WindowEvents::MOUSE_BUTTON_ARGS args)
		{
			OnMouseButton(args);
		});
		return this;
	}
	void ButtonComponent::Release()
	{
		delete(this);
	}
	void ButtonComponent::SetActive(bool)
	{
		/*nothing*/
	}
	ComponentTags ButtonComponent::GetTag()
	{
		return ComponentTags::COMPONENT_TAG_BUTTON;
	}

	void ButtonComponent::OnMouseButton(Pipeline::Window::WindowEvents::MOUSE_BUTTON_ARGS args)
	{
		// Mouse button change!

		Element& rElement = Hierarchy::sp_ActiveInstance->GetElement(m_ElementUID);

		if (!rElement.GetActiveState() || ButtonEventHandler.GetCount() == 0)
			return;

		// Get element transform
		Transform transform = rElement.GetTransform();
		
		// Get mouse position
		double mouseX, mouseY;
		glfwGetCursorPos(args, &mouseX, &mouseY);
		mouseY = Pipeline::GenericPipeline::s_ActiveCamera.GetScreenSize().Y - mouseY; // Invert

		// Test whether in bounds
		if (mouseX < transform.ScreenPosition.X || mouseY < transform.ScreenPosition.Y ||
			mouseX >= transform.ScreenPosition.X + transform.ScreenScale.X || mouseY >= transform.ScreenPosition.Y + transform.ScreenScale.Y)
			return;

		// Invoke button events
		ButtonEventHandler.Invoke(args);
	}
}