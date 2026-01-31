#pragma once
#include "GP2D/Framework.h"
#include "GP2D/ShaderType/BaseShaderType.h"
#include <vector>

namespace GraphicsPipeline2D
{
	class GRAPHICSPIPELINE2D_API ShadersContainer
	{
	public:
		typedef std::vector<ShaderType::BaseShaderType*> SHADERS_CONTAINER;

		ShadersContainer();
		void Release();

		SHADERS_CONTAINER::iterator GetBegin();
		SHADERS_CONTAINER::iterator GetEnd();

		// Use this to add shaders that need to be compiled
		void RegisterShader(ShaderType::BaseShaderType* pShader);
		
		// Used to compile shaders
		int CompileShaderFromCode(GLuint* ppShader, GLenum shaderType, const char* pShaderCode);
		
		// Loads the data in a file and iterprets it as text
		static void LoadShaderCodeFromFile(const char* pFullFilePath, const char** ppOutShaderCode);

		template<typename TYPE>
		inline TYPE* TryGetShader(int id)
		{
			if (id >= m_ShaderObjects.size())
				return nullptr;
			ShaderType::BaseShaderType* pShader = m_ShaderObjects[id];
			return (TYPE*)pShader;
		}

		static void TryUpdateBuiltinUniformProperties(GLuint program);

		/// <returns>The location of the attribute</returns>
		static GLint TryEnableVertexAttribute(GLuint program,
			const char* const pName,
			GLint size,
			GLenum type,
			GLsizei stride,
			const void* pAttribute);
		
		static inline unsigned int RGBA_To_UINT(int r, int g, int b, int a)
		{
			// Each channel is 8 bits.
			return ((r & 0xff) << 24) + ((g & 0xff) << 16) + ((b & 0xff) << 8)
				+ (a & 0xff);
		}

	private:
		SHADERS_CONTAINER m_ShaderObjects;
	};
}