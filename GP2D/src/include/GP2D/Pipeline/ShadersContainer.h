#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/Pipeline/Shader/BaseShaderType.h"
#include <unordered_map>

namespace GP2D::Pipeline
{
	class GP2D_API ShadersContainer
	{
		typedef std::unordered_map<std::string, Shader::BaseShaderType*> SHADERS_CONTAINER;
	private:
		SHADERS_CONTAINER m_ShaderObjects;
	public:

		ShadersContainer();
		void Release();

		SHADERS_CONTAINER::iterator GetBegin();
		SHADERS_CONTAINER::iterator GetEnd();

		// Use this to add shaders that need to be compiled.
		// Registers with the shader name.
		void RegisterShader(Shader::BaseShaderType* pShader);

		// Used to compile shaders
		int CompileShaderFromCode(UINT* ppShader, GP2D_ENUM shaderType, const char* pShaderCode);

		// Loads the data in a file and iterprets it as text
		static void LoadShaderCodeFromFile(const char* pFullFilePath, const char** ppOutShaderCode);

		template<typename TYPE>
		inline TYPE* TryGetShader(std::string name)
		{
			if (!m_ShaderObjects.contains(name))
				return nullptr;
			Shader::BaseShaderType* pShader = m_ShaderObjects.at(name);
			return (TYPE*)pShader;
		}

		static void TryUpdateBuiltinUniformProperties(Shader::BaseShaderType* pShader);

		/// <returns>The location of the attribute</returns>
		static INT TryEnableVertexAttribute(UINT program,
			const char* const pName,
			INT size,
			GP2D_ENUM type,
			GP2D_SIZEI stride,
			const void* pAttribute);

		static inline unsigned int RGBA_To_UINT(int r, int g, int b, int a)
		{
			// Each channel is 8 bits.
			return ((r & 0xff) << 24) + ((g & 0xff) << 16) + ((b & 0xff) << 8)
				+ (a & 0xff);
		}

	};
}