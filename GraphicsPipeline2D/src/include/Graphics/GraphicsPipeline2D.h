#pragma once
// TODO: Maybe rename Graphics directory to Graphics2D or GP2D or GraphicsPipeline2D

#include "Graphics/Framework.h"

#include "Graphics/IGraphicsPipeline.h"
#include "Graphics/ShaderType/IShaderType.h"
#include "Graphics/RenderLayer.h"
#include "Graphics/Camera.h"

#include <unordered_map>
#include <vector>
//#include <string>

namespace GraphicsPipeline2D
{
#define GRAPHICS_PIPELINE2D_H

	// TODO: Maybe rename to GenericPipeline or Pipeline
	// A generic pipeline that allows the easy creation and dynamic use of shaders
	// Stores all meshes and shaders.
	// Uses the GLFW3 and GLEW libraries.
	class GraphicsPipeline2D : public IGraphicsPipeline
	{
	private:
		typedef unsigned int UINT;

		std::vector<ShaderType::IShaderType*> m_AllShaderObjects;
		std::vector<RenderLayer> m_Layers;
		std::unordered_map<std::string, GLint> m_UniformVariableLocations;

		GLuint m_VertexBufferName;
		// The vertex array that contains vertices to draw with glDrawArrays()
		GLuint mp_VertexArray;

		// Compiles the collection of shaders
		/// <returns> The count of shaders that failed to compile </returns>
		GRAPHICSPIPELINE2D_API virtual int CompileShaders() override;
	public:

		static const int MAX_GL_ERRORS;

		enum
		{
			GP2D_BASE_SHADER = 0,
			GP2D_TILEMAP_SHADER = 1,
			GP2D_PLAYER_SHADER = 2,
			GP2D_TEXTURE_SHADER = 3
		};

		Camera ActiveCamera;

		GRAPHICSPIPELINE2D_API GraphicsPipeline2D();

		// Note: add shaders before calling this function because they are only compiled after this point
		GRAPHICSPIPELINE2D_API virtual void Initialize() override;

		// Go through all the meshes in each render layer and draw the vertex data through their shaders.
		// Assumes the shaders all inherit  Shader
		GRAPHICSPIPELINE2D_API virtual void RenderScene() override;

		// Releases all mesh and shader data
		GRAPHICSPIPELINE2D_API virtual void Release() override;


		// TODO: Separate all render layer related stuff into a class Hierarchy that contains it
		GRAPHICSPIPELINE2D_API void InsertLayer(int index, RenderLayer& rLayer);
		GRAPHICSPIPELINE2D_API void InsertLayer(int index, RenderLayer&& rLayer);
		GRAPHICSPIPELINE2D_API RenderLayer& GetLayer(int index);
		GRAPHICSPIPELINE2D_API int GetLayersCount();

		// TODO: Possibly separated all shader related stuff into a class ShaderRegistry/ShadersContainer

		// Loads the data in a file and iterprets it as text
		static GRAPHICSPIPELINE2D_API std::string LoadShaderCodeFromFile(const char* fullFilePath);

		// Use this to add shaders that need to be compiled
		GRAPHICSPIPELINE2D_API void RegisterShader(ShaderType::IShaderType* pShader);
		// TODO: Examine use of CompileShader and IShaderType::Compile()
		// Used to compile shaders
		GRAPHICSPIPELINE2D_API int CompileShaderFromCode(GLuint* ppShader, GLenum shaderType, const char* pShaderCode);

		template<typename TYPE>
		inline TYPE* TryGetShader(int id)
		{
			if (id >= m_AllShaderObjects.size())
				return nullptr;
			ShaderType::IShaderType* pShader = m_AllShaderObjects[id];
			return (TYPE*)pShader;
		}

		/// <summary>
		/// 
		/// </summary>
		/// <returns>The location of the attribute</returns>
		GRAPHICSPIPELINE2D_API GLint TryEnableVertexAttribute(GLuint program,
			const char* const pName,
			GLint size,
			GLenum type,
			GLsizei stride,
			const void* pAttribute);
		GRAPHICSPIPELINE2D_API int UpdateUniformLocation(int program, std::string name);
		GRAPHICSPIPELINE2D_API GLint GetUniformLocation(std::string name);

		static inline UINT RGBA_To_UINT(int r, int g, int b, int a)
		{
			// Each channel is 8 bits.
			return ((r & 0xff) << 24) + ((g & 0xff) << 16) + ((b & 0xff) << 8)
				+ (a & 0xff);
		}
	};
}