#pragma once
#include "GP2D/Framework.h"
#include "GP2D/IPipeline.h"
#include "GP2D/RenderHierarchy.h"
#include "GP2D/ShadersContainer.h"
#include "GP2D/Camera.h"

namespace GraphicsPipeline2D
{
#define GENERIC_PIPELINE_H
	// TODO: consider making GenericPipeline static
	// A generic pipeline that allows the easy creation and dynamic use of shaders
	// Stores all meshes and shaders.
	// Uses the GLFW3 and GLEW libraries.
	class GRAPHICSPIPELINE2D_API GenericPipeline : public IPipeline
	{
	private:
		GLuint m_VertexBufferName;
		// The vertex array that contains vertices to draw with glDrawArrays()
		GLuint mp_VertexArray;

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