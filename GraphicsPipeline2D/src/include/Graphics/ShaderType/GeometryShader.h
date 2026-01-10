#pragma once
#include "Graphics/ShaderType/IShaderType.h"
#include "Graphics/ShaderInformation/BaseShaderInformation.h" 
#include <string>

namespace GraphicsPipeline2D::ShaderType
{
	// The default shader used for most objects that provides fragment and vertex shader capabilities
	struct GeometryShader : IShaderType
	{
	private:
		GLuint mp_VertexShader;
		GLuint mp_FragmentShader;

		std::string m_Name;
		std::string m_VertexShaderCode;
		std::string m_FragmentShaderCode;

		GRAPHICSPIPELINE2D_API bool ParseCode(std::string code, std::string *pVertCode, std::string *pFragCode);
	public:
		// TODO: Rethink how shaders are created, used, and properties are passed
		ShaderInformation::BaseShaderInformation* const p_ShaderInformation;

		/// <summary>
		/// The filepath relative to this project. e.g. "Shaders/DefaultShader.shader"
		/// </summary>
		/// <param name="filepath"></param>
		GRAPHICSPIPELINE2D_API GeometryShader(std::string name, std::string filepath, ShaderInformation::BaseShaderInformation* pShaderInformation);

		GRAPHICSPIPELINE2D_API virtual int Compile(IGraphicsPipeline* pPipeline) override;
		
		GRAPHICSPIPELINE2D_API virtual void Release() override;

		GRAPHICSPIPELINE2D_API virtual GLuint GetProgram() override;
		GRAPHICSPIPELINE2D_API virtual std::string GetName() override;
	};
}