#pragma once
#include "GP2D/GUI/Components/IComponent.h"
#include "GP2D/Pipeline/Mesh/Mesh.h"

namespace GP2D::GUI::Components
{
	struct GP2D_API SpriteComponent : public IComponent
	{
	public:
		Pipeline::Mesh::Mesh* p_Mesh;

		// Creates mesh
		virtual IComponent* Initialize(const Pipeline::GP2D_UID elementUID) override;
		virtual void Release() override;
		virtual void SetActive(bool isActive) override;
		virtual ComponentTags GetTag() override;

		// Given the name of a registered texture, and the id of the shader for the mesh to use
		SpriteComponent(const char* textureName, unsigned int renderLayerID, unsigned int shaderID);
	private:
		const char* const m_TextureName;
		const unsigned int m_RenderLayerID;
		const unsigned int m_ShaderID;

		// Updates mesh when transformations occur
		static void OnTransform(Pipeline::GP2D_UID elementUID);
	};
}