#pragma once
#include "GP2D/Framework.h"
#include "GP2D/Mesh/Mesh.h"
#include "GP2D/ShaderInformation/BaseShaderInformation.h"

namespace GraphicsPipeline2D::ShaderInformation
{
	struct ShaderInformation : public BaseShaderInformation
	{
	public:
		const char* ShadeColorName = "ShadeColor";

		// Generates(if necessary) and sets the data of vertex buffers and arrays, and enables the attributes.
		GRAPHICSPIPELINE2D_API virtual int UpdateVertexData(
			IPipeline *pPipeline,
			Mesh::Mesh *pMesh, 
			GLuint vertexBufferName, 
			GLuint pVertexArray, 
			const Math::Vertex2D* pVertexBuffer, 
			int count);
		GRAPHICSPIPELINE2D_API virtual int UpdateUniformVariables(IPipeline* pPipeline) override;
		inline virtual void Release() override {/*nothing*/ };
	};
}