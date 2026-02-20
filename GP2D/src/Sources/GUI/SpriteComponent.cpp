#include "GP2D/GUI/Components/SpriteComponent.h"
#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/GenericPipeline.h"

namespace GP2D::GUI::Components
{
	// TODO: REVISE SPRITECOMPONENT

	ComponentTags SpriteComponent::GetTag()
	{
		return ComponentTags::COMPONENT_TAG_SPRITE;
	}

	IComponent* SpriteComponent::Initialize(unsigned long elementUID)
	{
		Element& rElement = Hierarchy::sp_ActiveInstance->GetElement(elementUID);
		// Subscribe event
		rElement.TransformEventHandler.Subscribe(OnTransform);
		
		// Mesh
		p_Mesh = new Mesh::Mesh();
		p_Mesh->Origin = { 0,0 };
		p_Mesh->Scale = { 1,1 };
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
			0, 6, 1//(int)GP2D_TEXTURE_SHADER
		};
		// TODO: textures could probably be retrieved once and then accessed through a map
		// TODO: set texture
		// Set the mesh to pass a texture along to the shader
		//pMesh->Texture = GraphicsPipeline::Texture::LoadBMPTextureFromFile(fullTexturePath);
		
		// TODO: Hanlde gui layer
		GenericPipeline::s_Hierarchy.GetLayer(0).RegisterMesh(p_Mesh);

		return this;
	}
	void SpriteComponent::Release()
	{
		delete(this);
	}

	SpriteComponent::SpriteComponent(const char* imagePath) : m_ImagePath(imagePath), p_Mesh(nullptr)
	{/*nothing*/}

	void SpriteComponent::OnTransform(unsigned long elementUID)
	{
		Element& rElement = Hierarchy::sp_ActiveInstance->GetElement(elementUID);
		Transform transform = rElement.GetTransform();
		SpriteComponent* sprite = (SpriteComponent*)rElement.GetComponent(ComponentTags::COMPONENT_TAG_SPRITE);

		sprite->p_Mesh->Origin = transform.GlobalPosition;
		sprite->p_Mesh->Scale = transform.GlobalScale;
	}
}