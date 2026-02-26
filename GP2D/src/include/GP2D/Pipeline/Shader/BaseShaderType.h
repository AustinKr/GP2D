#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Pipeline/GraphicsTypes.h"
#include "GP2D/Math/Vertex2D.h"
#include "GP2D/Pipeline/IPipeline.h"
#include "GP2D/Pipeline/Shader/ShaderPropertyManager.h"
#include <string>
#include <functional>
#include <optional>

namespace GP2D::Pipeline::Shader
{
	// TODO: Make it so that glsl can specify default properties
	// Base struct for shaders (contains abstract functions and cannot be instanced)
	// Derived structs should:
	// compile individual glsl shader code into shader objects,
	// and create a program linked to these objects
	struct GP2D_API BaseShaderType
	{
		// Used externally to update/set any uniforms, buffers, or other
		// Given a pointer to this, and void* as any extra data passed along by the mesh
		std::function<void(BaseShaderType*, void*)> UpdatePropertiesCallback;
		// Properties can only be set after the program is compiled
		ShaderPropertyManager PropertyManager;
		
		// If the derived shader uses the Position and UV coordinate attributes provided by the pipeline, this is where they should be enabled
		virtual void UpdateVertexData(
			IPipeline* pPipeline,
			UINT vertexBufferName,
			UINT pVertexArray,
			const Math::Vertex2D* pVertexBuffer,
			int count) = 0;

		// Creates and compiles shaders from shader code. Also creates a program and attaches shader to it.
		virtual int Compile(IPipeline* pPipeline) = 0;
		
		// Deletes this object (and any other associated that should also be deleted). Also deattach from the program.
		virtual void Release() = 0;

		virtual UINT GetProgram() = 0;
		virtual std::string GetName() = 0;
	};
}