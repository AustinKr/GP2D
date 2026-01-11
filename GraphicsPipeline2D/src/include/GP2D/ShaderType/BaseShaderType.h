#pragma once
#include "GP2D/Framework.h"
#include "Math/math.h"
#include "GP2D/IPipeline.h"
#include "GP2D/ShaderType/ShaderProperties.h"
#include <string>

namespace GraphicsPipeline2D::ShaderType
{
	// Base struct for shaders (contains abstract functions and cannot be instanced)
	// Derived structs should:
	// compile individual glsl shader code into shader objects,
	// and create a program linked to these objects
	struct BaseShaderType
	{
		ShaderProperties Properties;

		// If the derived shader uses the Position and UV coordinate attributes provided by the pipeline, this is where they should be enabled
		virtual void UpdateVertexData(
			IPipeline* pPipeline,
			GLuint vertexBufferName,
			GLuint pVertexArray,
			const Math::Vertex2D* pVertexBuffer, // TODO: Don't need to store gl types in Math library
			int count) = 0;

		// Creates and compiles shaders from shader code. Also creates a program and attaches shader to it.
		virtual int Compile(IPipeline* pPipeline) = 0;
		
		// Deletes this object (and any other associated that should also be deleted). Also deattach from the program.
		virtual void Release() = 0;

		virtual GLuint GetProgram() = 0;
		virtual std::string GetName() = 0;
	};
}