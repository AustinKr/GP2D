#pragma once
#include "GP2D/ShaderType/BaseShaderType.h"
#include <string>

namespace GraphicsPipeline2D::ShaderType
{
	// The default shader used for most objects that provides fragment and vertex shader capabilities
	struct GRAPHICSPIPELINE2D_API GeometryShader : BaseShaderType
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

		bool ParseCode(std::string code, std::string *pVertCode, std::string *pFragCode);
	public:

		/// <summary>
		/// The filepath relative to this project. e.g. "Shaders/DefaultShader.shader"
		/// </summary>
		/// <param name="filepath"></param>
		GeometryShader(std::string name, std::string filepath);
		virtual void UpdateVertexData(
			IPipeline* pPipeline,
			GLuint vertexBufferName,
			GLuint pVertexArray,
			const Vertex2D* pVertexBuffer,
			int count) override;

		virtual int Compile(IPipeline* pPipeline) override;
		
		virtual void Release() override;

		virtual GLuint GetProgram() override;
		virtual std::string GetName() override;
	};
}