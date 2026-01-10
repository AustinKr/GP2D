#include "Graphics/Mesh/Mesh.h"
#include "Graphics/ShaderType/GeometryShader.h"
#include "Graphics/ShaderInformation/ShaderInformation.h"
#include "Graphics/GraphicsPipeline2D.h"

namespace GraphicsPipeline2D::Mesh
{
	void Mesh::TransformVertexCoordinates(IGraphicsPipeline* pPipeline, Math::Vertex2D buffer[3])
	{
		GraphicsPipeline2D* pPipeline2D = (GraphicsPipeline2D*)pPipeline;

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

	Mesh::Mesh(bool useWorldCoordinates) : IsActive(true), Origin{}, Scale(1, 1), Vertices{}, Triangles{}, Shaders{}, UseWorldCoordinates(useWorldCoordinates), Texture{}, color{ 1,1,1,1 }
	{
		/*nothing*/
	}

	void Mesh::Render(IGraphicsPipeline* pPipeline, GLuint vertexBufferName, GLuint pVertexArray)
	{
		// TODO: Error handling for the vertices, triangles, and shaders
		if (!IsActive)
			return;

		GraphicsPipeline2D* pPipeline2D = (GraphicsPipeline2D*)pPipeline;
		Math::Vertex2D vertexBuffer[3] = { {}, {}, {} };

		for (int s = 0; s < Shaders.size() / 3; s++) // mesh.Shaders should be a multiple of 3
		{
			for (int i = Shaders[s * 3]; i < Shaders[s * 3 + 1]; i++) // Iterate through the triangles specified by the  Shaders  collection
			{
				int triangle = i * 3; // Get the index

				// Set data into a continuous collection
				// Apply scaling a transformation from world or screen to viewport to open gl coordinates where (-1, -1) is the bottom left corner of the screen and (1, 1) is the top right.

				// Prepare vertex buffer
				vertexBuffer[0] = Vertices[Triangles[triangle]];
				vertexBuffer[1] = Vertices[Triangles[triangle + 1]];
				vertexBuffer[2] = Vertices[Triangles[triangle + 2]];
				TransformVertexCoordinates(pPipeline2D, vertexBuffer);

				ShaderType::GeometryShader* pShader = pPipeline2D->TryGetShader<ShaderType::GeometryShader>(Shaders[s * 3 + 2]); // Get the shader
				((ShaderInformation::ShaderInformation*)pShader->p_ShaderInformation)->UpdateVertexData(pPipeline2D, this, vertexBufferName, pVertexArray, vertexBuffer, 3);
				
				glUseProgram(pShader->GetProgram()); // Set the program

				// Draw triangles
				glDrawArrays(GL_TRIANGLES, 0, 3);
			}
		}
	}

	void Mesh::Release()
	{
		if (Texture.p_Colors != nullptr && Texture.ColorsSize != 0)
			delete[](Texture.p_Colors);
		delete(this);
	}
}