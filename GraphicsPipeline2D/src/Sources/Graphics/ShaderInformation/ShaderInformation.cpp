#include "Graphics/ShaderInformation/ShaderInformation.h"
#include "Graphics/GraphicsPipeline2D.h"
#include "Graphics/Window.h"

namespace GraphicsPipeline2D::ShaderInformation
{
	int ShaderInformation::UpdateVertexData(
		IGraphicsPipeline* pPipeline,
		Mesh::Mesh* pMesh,
		GLuint vertexBufferName,
		GLuint pVertexArray,
		const Math::Vertex2D* pVertexBuffer,
		int count)
	{
		GraphicsPipeline2D* pPipeline2D = (GraphicsPipeline2D*)pPipeline;

		int returnCode = IGraphicsPipeline::GP_SUCCESS;
		
		// Set gl buffer data
		glBindBuffer(GL_ARRAY_BUFFER, vertexBufferName);
		glBufferData(GL_ARRAY_BUFFER, count * sizeof(Math::Vertex2D), pVertexBuffer, GL_STATIC_DRAW);
		Window::TryPrintGlError();

		// Get the variables we know are contained in the now-linked program

		glBindVertexArray(pVertexArray);
		p_Position = ((GraphicsPipeline2D*)pPipeline2D)->TryEnableVertexAttribute(p_Program, "vPos", 2, GL_FLOAT, sizeof(Math::Vertex2D), (const void*)offsetof(Math::Vertex2D, pos));
		p_UVPosition = ((GraphicsPipeline2D*)pPipeline2D)->TryEnableVertexAttribute(p_Program, "vUvCoord", 3, GL_FLOAT, sizeof(Math::Vertex2D), (const void*)offsetof(Math::Vertex2D, uvCoord));
		UpdateUniformVariables(pPipeline2D);
		
		// Set color
		glUniform4f(((GraphicsPipeline2D*)pPipeline2D)->GetUniformLocation(ShadeColorName), pMesh->color.X, pMesh->color.Y, pMesh->color.Z, pMesh->color.W);

		return returnCode;
	}

	int ShaderInformation::UpdateUniformVariables(IGraphicsPipeline* pPipeline)
	{
		((GraphicsPipeline2D*)pPipeline)->UpdateUniformLocation(p_Program, ShadeColorName);
		return IGraphicsPipeline::GP_SUCCESS;
	}
}