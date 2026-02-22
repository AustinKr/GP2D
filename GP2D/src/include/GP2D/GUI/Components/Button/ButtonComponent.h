#pragma once
#include "GP2D/GUI/Components/IComponent.h"
#include "GP2D/GUI/Components/Button/ButtonEventHandler.h"
#include "GP2D/Pipeline/Window/WindowEvents.h"

namespace GP2D::GUI::Components::Button
{
	struct GP2D_API ButtonComponent : public IComponent
	{
	public:
		ButtonEventHandler<Window::WindowEvents::MOUSE_BUTTON_ARGS> ButtonEventHandler;

		ButtonComponent();

		// Subscribes to MouseButtonEventHandler in MasterWindow
		virtual IComponent* Initialize(unsigned long elementUID) override;
		virtual void Release() override;

		virtual ComponentTags GetTag() override;

	private:
		void OnMouseButton(Pipeline::Window::WindowEvents::MOUSE_BUTTON_ARGS args, unsigned long elementUID);
	};
}