#include "GP2D/Pipeline/Mesh/Mesh.h"
#include "GP2D/Pipeline/Shader/GeometryShader.h"
#include "GP2D/Pipeline/GenericPipeline.h"
#include "GP2D/Pipeline/Window/Window.h"

#include "glFramework.h"

namespace GP2D::Pipeline::Mesh
{
	void Mesh::TransformVertexCoordinates(IPipeline* pPipeline, Math::Vertex2D buffer[3])
	{
		GenericPipeline* pPipeline2D = (GenericPipeline*)pPipeline;

		if (UseWorldCoordinates)
		{
			buffer[0].pos =
				GP2D::Pipeline::Camera::ViewportToGL(
					pPipeline2D->s_ActiveCamera.WorldToViewport(buffer[0].pos * Scale + Origin));
			buffer[1].pos =
				GP2D::Pipeline::Camera::ViewportToGL(
					pPipeline2D->s_ActiveCamera.WorldToViewport(buffer[1].pos * Scale + Origin));
			buffer[2].pos =
				GP2D::Pipeline::Camera::ViewportToGL(
					pPipeline2D->s_ActiveCamera.WorldToViewport(buffer[2].pos * Scale + Origin));
			return;
		}
		buffer[0].pos =
			GP2D::Pipeline::Camera::ViewportToGL(
				pPipeline2D->s_ActiveCamera.ScreenToViewport(buffer[0].pos * Scale + Origin));
		buffer[1].pos =
			GP2D::Pipeline::Camera::ViewportToGL(
				pPipeline2D->s_ActiveCamera.ScreenToViewport(buffer[1].pos * Scale + Origin));
		buffer[2].pos =
			GP2D::Pipeline::Camera::ViewportToGL(
				pPipeline2D->s_ActiveCamera.ScreenToViewport(buffer[2].pos * Scale + Origin));
	}

	Mesh::Mesh(bool useWorldCoordinates, void* pExtraData, bool shouldReleaseData) :
		Origin{},
		Scale(1, 1),
		Vertices{},
		Triangles{},
		Shaders{},
		UseWorldCoordinates(useWorldCoordinates),
		p_ExtraData(pExtraData),
		m_ShouldReleaseData(shouldReleaseData)
	{
		IsActive = true;
	}

	bool Mesh::Render(IPipeline* pPipeline, UINT vertexBufferName, UINT pVertexArray)
	{
		if (!IsActive)
			return true;

		if (Triangles.size() % 3 != 0)
		{
			fprintf(stderr, "-error invalid mesh triangles\n");
			return false;
		}

		GenericPipeline* pPipeline2D = (GenericPipeline*)pPipeline;
		Math::Vertex2D vertexBuffer[3] = { {}, {}, {} };

		// Go through mesh shader groups
		for (int shaderID = 0; shaderID < Shaders.size(); shaderID++)
		{
			// Information
			int trianglesFirst = Shaders[shaderID].Head, trianglesEnd = Shaders[shaderID].End;
			const char* shaderName = Shaders[shaderID].Shader;
			// Iterate through the triangles specified by mesh shader groups
			for (int triangle = trianglesFirst / 3; triangle < trianglesEnd / 3; triangle++)
			{
				// Set data into a continuous collection
				// Apply scaling a transformation from world or screen to viewport to open gl coordinates where (-1, -1) is the bottom left corner of the screen and (1, 1) is the top right.

				// Prepare vertex buffer
				vertexBuffer[0] = Vertices[Triangles[triangle * 3]];
				vertexBuffer[1] = Vertices[Triangles[triangle * 3 + 1]];
				vertexBuffer[2] = Vertices[Triangles[triangle * 3 + 2]];
				TransformVertexCoordinates(pPipeline2D, vertexBuffer);

				// Get the shader
				Shader::GeometryShader* pShader = pPipeline2D->s_Shaders.TryGetShader<Shader::GeometryShader>(shaderName);
				// Update vertex data
				pShader->UpdateVertexData(pPipeline2D, vertexBufferName, pVertexArray, vertexBuffer, 3);
				// Set the program
				glUseProgram(pShader->GetProgram());
				// Set shader uniform properties
				ShadersContainer::TryUpdateBuiltinUniformProperties(pShader);
				if (pShader->UpdatePropertiesCallback != nullptr)
					pShader->UpdatePropertiesCallback(pShader, p_ExtraData);

				// Draw triangles
				glDrawArrays(GL_TRIANGLES, 0, 3);
			}
		}

		Window::Window::TryPrintGlError();
		return true;
	}

	void Mesh::Release()
	{
		if (m_ShouldReleaseData && p_ExtraData != nullptr)
			delete(p_ExtraData);
		delete(this);
	}
}