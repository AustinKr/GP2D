#include "GP2D/GUI/Components/SpriteComponent.h"
#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/Pipeline/GenericPipeline.h"

namespace GP2D::GUI::Components
{
	// TODO: REVISE SPRITECOMPONENT

	IComponent* SpriteComponent::Initialize(Pipeline::GP2D_UID elementUID)
	{
		Element& rElement = Hierarchy::sp_ActiveInstance->GetElement(elementUID);
		
		// Mesh
		p_Mesh = new Pipeline::Mesh::Mesh();
		// convert global(-screenWidth/2, screenWidth/2) back to open gl coords(-.5, .5)
		p_Mesh->Origin = Pipeline::GenericPipeline::s_ActiveCamera.ScreenToViewport(rElement.GetTransform().GlobalPosition);
		p_Mesh->Scale = Pipeline::GenericPipeline::s_ActiveCamera.ScreenToViewport(rElement.GetTransform().GlobalScale);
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
			0, 6, 0//(int)GP2D_TEXTURE_SHADER
		};
		// TODO: textures could probably be retrieved once and then accessed through a map
		// TODO: set texture
		// Set the mesh to pass a texture along to the shader
		//pMesh->Texture = GraphicsPipeline::Texture::LoadBMPTextureFromFile(fullTexturePath);
		
		// TODO: Hanlde gui layer
		Pipeline::GenericPipeline::s_Hierarchy.GetLayer(0).RegisterMesh(p_Mesh);
		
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

	SpriteComponent::SpriteComponent(const char* imagePath) : m_ImagePath(imagePath), p_Mesh(nullptr)
	{/*nothing*/}

	void SpriteComponent::OnTransform(Pipeline::GP2D_UID elementUID)
	{
		Element& rElement = Hierarchy::sp_ActiveInstance->GetElement(elementUID);
		Transform transform = rElement.GetTransform();
		SpriteComponent* sprite = (SpriteComponent*)rElement.GetComponent(ComponentTags::COMPONENT_TAG_SPRITE);

		// convert global(-screenWidth/2, screenWidth/2) back to open gl coords(-.5, .5)
		sprite->p_Mesh->Origin = Pipeline::GenericPipeline::s_ActiveCamera.ScreenToViewport(rElement.GetTransform().GlobalPosition);
		sprite->p_Mesh->Scale = Pipeline::GenericPipeline::s_ActiveCamera.ScreenToViewport(rElement.GetTransform().GlobalScale);
	}
}