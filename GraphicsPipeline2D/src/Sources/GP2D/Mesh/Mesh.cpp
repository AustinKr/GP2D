#include "GP2D/Mesh/Mesh.h"
#include "GP2D/ShaderType/GeometryShader.h"
#include "GP2D/GenericPipeline.h"
#include "GP2D/Window/Window.h"

namespace GraphicsPipeline2D::Mesh
{
	void Mesh::TransformVertexCoordinates(IPipeline* pPipeline, Vertex2D buffer[3])
	{
		GenericPipeline* pPipeline2D = (GenericPipeline*)pPipeline;

		if (UseWorldCoordinates)
		{
			buffer[0].pos = pPipeline2D->ActiveCamera.WorldToViewport(buffer[0].pos * Scale + Origin) * 2.0 - Math::Vector2(1, 1);
			buffer[1].pos = pPipeline2D->ActiveCamera.WorldToViewport(buffer[1].pos * Scale + Origin) * 2.0 - Math::Vector2(1, 1);
			buffer[2].pos = pPipeline2D->ActiveCamera.WorldToViewport(buffer[2].pos * Scale + Origin) * 2.0 - Math::Vector2(1, 1);
			return;
		}
		buffer[0].pos = pPipeline2D->ActiveCamera.ScreenToViewport(buffer[0].pos * Scale + Origin) * 2.0 - Math::Vector2(1, 1);
		buffer[1].pos = pPipeline2D->ActiveCamera.ScreenToViewport(buffer[1].pos * Scale + Origin) * 2.0 - Math::Vector2(1, 1);
		buffer[2].pos = pPipeline2D->ActiveCamera.ScreenToViewport(buffer[2].pos * Scale + Origin) * 2.0 - Math::Vector2(1, 1);
	}

	Mesh::Mesh(bool useWorldCoordinates) : Origin{}, Scale(1, 1), Vertices{}, Triangles{}, Shaders{}, UseWorldCoordinates(useWorldCoordinates), Texture{}, color{ 1,1,1,1 }
	{
		IsActive = true;
	}

	bool Mesh::Render(IPipeline* pPipeline, GLuint vertexBufferName, GLuint pVertexArray)
	{
		if (!IsActive)
			return true;

		if (Triangles.size() % 3 != 0)
		{
			fprintf(stderr, "-error invalid mesh triangles\n");
			return false;
		}
		if (Shaders.size() % 3 != 0)
		{
			fprintf(stderr, "-error invalid mesh shaders\n");
			return false;
		}

		GenericPipeline* pPipeline2D = (GenericPipeline*)pPipeline;
		Vertex2D vertexBuffer[3] = {{}, {}, {}};

		for (int s = 0; s < Shaders.size() / 3; s++) // mesh.Shaders should be a multiple of 3
		{
			int trianglesFirst = Shaders[s * 3], trianglesEnd = Shaders[s * 3 + 1], shader = Shaders[s * 3 + 2];
			for (int triangle = trianglesFirst / 3; triangle < trianglesEnd / 3; triangle++) // Iterate through the triangles specified by the  Shaders  collection
			{
				// Set data into a continuous collection
				// Apply scaling a transformation from world or screen to viewport to open gl coordinates where (-1, -1) is the bottom left corner of the screen and (1, 1) is the top right.

				// Prepare vertex buffer
				vertexBuffer[0] = Vertices[Triangles[triangle * 3]];
				vertexBuffer[1] = Vertices[Triangles[triangle * 3 + 1]];
				vertexBuffer[2] = Vertices[Triangles[triangle * 3 + 2]];
				TransformVertexCoordinates(pPipeline2D, vertexBuffer);
				
				// Get the shader
				ShaderType::GeometryShader* pShader = pPipeline2D->Shaders.TryGetShader<ShaderType::GeometryShader>(shader); 
				// Update vertex data
				pShader->UpdateVertexData(pPipeline2D, vertexBufferName, pVertexArray, vertexBuffer, 3); 
				// Set the program
				glUseProgram(pShader->GetProgram()); 
				// Set shader uniform properties
				ShadersContainer::TryUpdateBuiltinUniformProperties(pShader->GetProgram());
				pShader->UpdateUniformPropertiesCallback(pShader); 

				// Draw triangles
				glDrawArrays(GL_TRIANGLES, 0, 3);
			}
		}

		Window::Window::TryPrintGlError();
		return true;
	}

	void Mesh::Release()
	{
		if (Texture.p_Colors != nullptr && Texture.ColorsSize != 0)
			delete[](Texture.p_Colors);
		delete(this);
	}
}