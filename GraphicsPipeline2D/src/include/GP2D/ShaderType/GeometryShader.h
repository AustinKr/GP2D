#pragma once
#include "GP2D/ShaderType/BaseShaderType.h"
#include <string>

namespace GraphicsPipeline2D::ShaderType
{
	// The default shader used for most objects that provides fragment and vertex shader capabilities
	struct GeometryShader : BaseShaderType
	{
	private:
		GLuint mp_Program;

		GLuint mp_VertexShader;
		GLuint mp_FragmentShader;

		std::string m_Name;
		std::string m_VertexShaderCode;
		std::string m_FragmentShaderCode;

		// position  member of Vertex
		GLint mp_Position;
		// uvCoord  member of Vertex
		GLint mp_UVPosition;

		GRAPHICSPIPELINE2D_API bool ParseCode(std::string code, std::string *pVertCode, std::string *pFragCode);
	public:

		/// <summary>
		/// The filepath relative to this project. e.g. "Shaders/DefaultShader.shader"
		/// </summary>
		/// <param name="filepath"></param>
		GRAPHICSPIPELINE2D_API GeometryShader(std::string name, std::string filepath);
		GRAPHICSPIPELINE2D_API virtual void UpdateVertexData(
			IPipeline* pPipeline,
			GLuint vertexBufferName,
			GLuint pVertexArray,
			const Math::Vertex2D* pVertexBuffer,
			int count) override;

		GRAPHICSPIPELINE2D_API virtual int Compile(IPipeline* pPipeline) override;
		
		GRAPHICSPIPELINE2D_API virtual void Release() override;

		GRAPHICSPIPELINE2D_API virtual GLuint GetProgram() override;
		GRAPHICSPIPELINE2D_API virtual std::string GetName() override;
	};
}