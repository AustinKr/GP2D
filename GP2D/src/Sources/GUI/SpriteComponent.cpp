#include "GP2D/GUI/Components/SpriteComponent.h"
#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/Pipeline/GenericPipeline.h"

namespace GP2D::GUI::Components
{
	IComponent* SpriteComponent::Initialize(const Pipeline::GP2D_UID elementUID)
	{
		Element& rElement = Hierarchy::sp_ActiveInstance->GetElement(elementUID);
		
		// Mesh
		p_Mesh = new Pipeline::Mesh::Mesh(false); // Use screen coords
		p_Mesh->Origin = rElement.GetTransform().ScreenPosition;
		p_Mesh->Scale = rElement.GetTransform().ScreenScale;
		p_Mesh->Vertices =
		{
			{{0,0}, {0,0}},
			{{1, 0}, {1,0}},
			{{1, 1}, {1,1}},
			{{0, 1}, {0,1}}
		};
		p_Mesh->Triangles =
		{
			0, 1, 2,
			2, 3, 0
		};
		// TODO: Use default texture shader 
		p_Mesh->Shaders =
		{
			0, 6, m_ShaderID
		};
		// Set extra data
		p_Mesh->p_ExtraData = (void*)m_TextureName;

		// Register the mesh on the given layer
		Pipeline::GenericPipeline::s_Hierarchy.GetLayer(m_RenderLayerID).RegisterMesh(p_Mesh);
		
		// Subscribe event
		rElement.TransformEventHandler.Subscribe(OnTransform);

		return this;
	}
	void SpriteComponent::Release()
	{
		delete(this);
	}
	void SpriteComponent::SetActive(bool isActive)
	{
		if (p_Mesh != nullptr)
			p_Mesh->IsActive = isActive;
	}
	ComponentTags SpriteComponent::GetTag()
	{
		return ComponentTags::COMPONENT_TAG_SPRITE;
	}

	SpriteComponent::SpriteComponent(const char* textureName, unsigned int renderLayerID, unsigned int shaderID) :
		m_TextureName(textureName),
		m_RenderLayerID(renderLayerID),
		m_ShaderID(shaderID),
		p_Mesh(nullptr)
	{/*nothing*/}

	void SpriteComponent::OnTransform(Pipeline::GP2D_UID elementUID)
	{
		Element& rElement = Hierarchy::sp_ActiveInstance->GetElement(elementUID);
		SpriteComponent* sprite = (SpriteComponent*)rElement.GetComponent(ComponentTags::COMPONENT_TAG_SPRITE);

		sprite->p_Mesh->Origin = rElement.GetTransform().ScreenPosition;
		sprite->p_Mesh->Scale = rElement.GetTransform().ScreenScale;
	}
}