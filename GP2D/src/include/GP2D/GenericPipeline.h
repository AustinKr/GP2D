#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/IPipeline.h"
#include "GP2D/RenderHierarchy.h"
#include "GP2D/ShadersContainer.h"
#include "GP2D/Camera.h"
#include "GP2D/GraphicsTypes.h"


namespace GP2D
{
#define GENERIC_PIPELINE_H
	// TODO: consider making GenericPipeline static
	// A generic pipeline that allows the easy creation and dynamic use of shaders
	// Stores all meshes and shaders.
	// Uses the GLFW3 and GLEW libraries.
	class GP2D_API GenericPipeline : public IPipeline
	{
	private:
		GP2D_UINT m_VertexBufferName;
		// The vertex array that contains vertices to draw with glDrawArrays()
		GP2D_UINT mp_VertexArray;

		// Compiles the collection of shaders
		/// <returns> The count of shaders that failed to compile </returns>
		virtual int CompileShaders() override;
	public:

		static const int MAX_GL_ERRORS;

		RenderHierarchy Hierarchy;
		ShadersContainer Shaders;
		Camera ActiveCamera;

		GenericPipeline();

		// Note: add shaders before calling this function because they are only compiled after this point
		virtual void Initialize() override;

		// Go through all the meshes in each render layer and draw the vertex data through their shaders.
		// Assumes the shaders all inherit  Shader
		virtual void RenderScene() override;

		// Releases all mesh and shader data
		virtual void Release() override;
	};
}