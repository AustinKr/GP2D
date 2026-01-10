#pragma once
#include "Graphics/Framework.h"
#include "Graphics/IGraphicsPipeline.h"

namespace GraphicsPipeline2D::ShaderInformation
{
	struct BaseShaderInformation
	{
	public:
		// position  member of Vertex
		GLint p_Position;
		// uvCoord  member of Vertex
		GLint p_UVPosition;

		// The program
		GLuint p_Program;

		virtual void Release() = 0;
		// Used after the program is linked
		virtual int UpdateUniformVariables(IGraphicsPipeline* pPipeline) = 0;
	};
}