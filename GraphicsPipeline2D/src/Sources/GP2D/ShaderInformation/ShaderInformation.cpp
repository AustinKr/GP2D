#include "GP2D/ShaderInformation/ShaderInformation.h"
#include "GP2D/GenericPipeline.h"
#include "GP2D/Window.h"

namespace GraphicsPipeline2D::ShaderInformation
{
	int ShaderInformation::UpdateVertexData(
		IPipeline* pPipeline,
		Mesh::Mesh* pMesh,
		GLuint vertexBufferName,
		GLuint pVertexArray,
		const Math::Vertex2D* pVertexBuffer,
		int count)
	{
		GenericPipeline* pPipeline2D = (GenericPipeline*)pPipeline;

		int returnCode = IPipeline::GP_SUCCESS;
		
		// Set gl buffer data
		glBindBuffer(GL_ARRAY_BUFFER, vertexBufferName);
		glBufferData(GL_ARRAY_BUFFER, count * sizeof(Math::Vertex2D), pVertexBuffer, GL_STATIC_DRAW);
		Window::TryPrintGlError();

		// Get the variables we know are contained in the now-linked program

		glBindVertexArray(pVertexArray);
		p_Position = ((GenericPipeline*)pPipeline2D)->TryEnableVertexAttribute(p_Program, "vPos", 2, GL_FLOAT, sizeof(Math::Vertex2D), (const void*)offsetof(Math::Vertex2D, pos));
		p_UVPosition = ((GenericPipeline*)pPipeline2D)->TryEnableVertexAttribute(p_Program, "vUvCoord", 3, GL_FLOAT, sizeof(Math::Vertex2D), (const void*)offsetof(Math::Vertex2D, uvCoord));
		UpdateUniformVariables(pPipeline2D);
		
		// Set color
		glUniform4f(((GenericPipeline*)pPipeline2D)->GetUniformLocation(ShadeColorName), pMesh->color.X, pMesh->color.Y, pMesh->color.Z, pMesh->color.W);

		return returnCode;
	}

	int ShaderInformation::UpdateUniformVariables(IPipeline* pPipeline)
	{
		((GenericPipeline*)pPipeline)->UpdateUniformLocation(p_Program, ShadeColorName);
		return IPipeline::GP_SUCCESS;
	}
}