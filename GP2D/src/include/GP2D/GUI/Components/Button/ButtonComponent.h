#pragma once
#include "GP2D/GUI/Components/IComponent.h"
#include "GP2D/GUI/Components/Button/ButtonEventHandler.h"
#include "GP2D/Pipeline/Window/WindowEvents.h"

namespace GP2D::GUI::Components::Button
{
	struct GP2D_API ButtonComponent : public IComponent
	{
	public:
		ButtonEventHandler<Pipeline::Window::WindowEvents::MOUSE_BUTTON_ARGS> ButtonEventHandler;

		ButtonComponent();

		// Subscribes to MouseButtonEventHandler in MasterWindow
		virtual IComponent* Initialize(const Pipeline::GP2D_UID elementUID) override;
		virtual void Release() override;
		virtual void SetActive(bool) override;
		virtual ComponentTags GetTag() override;

	private:
		Pipeline::GP2D_UID m_ElementUID;

		void OnMouseButton(Pipeline::Window::WindowEvents::MOUSE_BUTTON_ARGS args);
	};
}