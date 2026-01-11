#pragma once
#include "GP2D/Framework.h"
#include "GP2D/ShaderType/IShaderType.h"
#include <string>
#include <unordered_map>
#include <vector>

namespace GraphicsPipeline2D
{
	class ShadersContainer
	{
	public:
		typedef std::vector<ShaderType::IShaderType*> SHADERS_CONTAINER;
		typedef std::unordered_map<std::string, GLint> ULOCATIONS_CONTAINER;

		ShadersContainer();
		void Release();

		GRAPHICSPIPELINE2D_API SHADERS_CONTAINER::iterator GetBegin();
		GRAPHICSPIPELINE2D_API SHADERS_CONTAINER::iterator GetEnd();

		// Use this to add shaders that need to be compiled
		GRAPHICSPIPELINE2D_API void RegisterShader(ShaderType::IShaderType* pShader);
		// TODO: Examine use of CompileShader and IShaderType::Compile()
		// Used to compile shaders
		GRAPHICSPIPELINE2D_API int CompileShaderFromCode(GLuint* ppShader, GLenum shaderType, const char* pShaderCode);

		template<typename TYPE>
		inline TYPE* TryGetShader(int id)
		{
			if (id >= m_ShaderObjects.size())
				return nullptr;
			ShaderType::IShaderType* pShader = m_ShaderObjects[id];
			return (TYPE*)pShader;
		}

		
		GRAPHICSPIPELINE2D_API int UpdateUniformLocation(int program, std::string name);
		GRAPHICSPIPELINE2D_API GLint GetUniformLocation(std::string name);

		/// <returns>The location of the attribute</returns>
		static GRAPHICSPIPELINE2D_API GLint TryEnableVertexAttribute(GLuint program,
			const char* const pName,
			GLint size,
			GLenum type,
			GLsizei stride,
			const void* pAttribute);
		
		// Loads the data in a file and iterprets it as text
		static GRAPHICSPIPELINE2D_API std::string LoadShaderCodeFromFile(const char* fullFilePath);
		
		static inline unsigned int RGBA_To_UINT(int r, int g, int b, int a)
		{
			// Each channel is 8 bits.
			return ((r & 0xff) << 24) + ((g & 0xff) << 16) + ((b & 0xff) << 8)
				+ (a & 0xff);
		}

	private:
		// TODO: Should probably try to make meshes and shaders not initialized on the heap
		SHADERS_CONTAINER m_ShaderObjects;
		ULOCATIONS_CONTAINER m_UniformVariableLocations;
	};
}