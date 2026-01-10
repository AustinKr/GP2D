#pragma once
#include "Graphics/Framework.h"
#include "Graphics/IGraphicsPipeline.h"
#include <string>

namespace GraphicsPipeline2D::ShaderType
{
	struct IShaderType
	{
	public:

		// Creates and compiles shaders from shader code. Also creates a program and attaches shader to it.
		virtual int Compile(IGraphicsPipeline* pPipeline) = 0;
		
		// Deletes this object (and any other associated that should also be deleted). Also deattach from the program.
		virtual void Release() = 0;

		virtual GLuint GetProgram() = 0;
		virtual std::string GetName() = 0;
	};
}