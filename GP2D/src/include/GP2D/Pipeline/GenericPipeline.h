#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Pipeline/IPipeline.h"
#include "GP2D/Pipeline/RenderHierarchy.h"
#include "GP2D/Pipeline/ShadersContainer.h"
#include "GP2D/Pipeline/Texture/TexturesRegistry.h"
#include "GP2D/Pipeline/Camera.h"
#include "GP2D/GraphicsTypes.h"

namespace GP2D::Pipeline
{
	// A generic pipeline that allows the easy creation and dynamic use of shaders
	// Stores all meshes and shaders.
	// Uses the GLFW3 and GLEW libraries.
	class GP2D_API GenericPipeline : public IPipeline
	{
	private:
		static UINT sm_VertexBufferName;
		// The vertex array that contains vertices to draw with glDrawArrays()
		static UINT smp_VertexArray;

		inline GenericPipeline() {/*nothing*/ }

		// Compiles the collection of shaders
		/// <returns> The count of shaders that failed to compile </returns>
		virtual int CompileShaders() override;

	public:
		static const int MAX_GL_ERRORS;

		static GenericPipeline s_Instance;

		// Stores and handles mesh data
		static RenderHierarchy s_Hierarchy;
		// Stores and handles the shaders
		static ShadersContainer s_Shaders;
		// Stores all the textures
		static Texture::TexturesRegistry s_Textures;

		static Camera s_ActiveCamera;

		// Note: add shaders before calling this function because they are only compiled after this point
		// Compiles shaders and subscribes camera to be resized
		virtual void Initialize() override;

		// Go through all the meshes in each render layer and draw the vertex data through their shaders.
		// Assumes the shaders all inherit  Shader
		virtual void RenderScene() override;

		// Releases all mesh, texture, and shader data
		virtual void Release() override;
	};
}