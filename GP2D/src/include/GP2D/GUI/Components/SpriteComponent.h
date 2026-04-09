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
		virtual IComponent* Initialize(const GP2D_UID elementUID) override;
		virtual void Release() override;
		virtual void SetActive(bool isActive) override;
		virtual ComponentTags GetTag() override;

		// Given the mesh extra data(properties passed to the shader), the id of the shader for the mesh to use, and whether to release the extra data
		SpriteComponent(void* pExtraData, const char* shaderName, unsigned int renderLayerID, bool shouldReleaseData = false);
	private:
		void* p_ExtraData;
		bool m_ShouldReleaseData;
		const unsigned int m_RenderLayerID;
		const const char* m_ShaderName;

		// Updates mesh when transformations occur
		static void OnTransform(GP2D_UID elementUID);
	};
}