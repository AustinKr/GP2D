#pragma once
#include "GP2D/GUI/Components/IComponent.h"
#include "GP2D/Mesh/Mesh.h"

namespace GP2D::GUI::Components
{
	struct GP2D_API SpriteComponent : public IComponent
	{
	public:
		Mesh::Mesh* p_Mesh;

		// Creates mesh
		virtual IComponent* Initialize(unsigned long elementUID) override;
		virtual void Release() override;
		virtual void SetActive(bool isActive) override;
		virtual ComponentTags GetTag() override;

		// Constructor gets information to create a mesh
		SpriteComponent(const char* imagePath);
	private:
		const char* m_ImagePath;

		// Updates mesh when transformations occur
		static void OnTransform(unsigned long elementUID);
	};
}