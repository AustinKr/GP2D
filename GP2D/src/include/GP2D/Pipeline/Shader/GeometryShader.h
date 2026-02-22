#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Pipeline/GraphicsTypes.h"
#include "GP2D/Pipeline/Shader/BaseShaderType.h"
#include "GP2D/Math/Vertex2D.h"
#include <string>

namespace GP2D::Pipeline::Shader
{
	// The default shader used for most objects that provides fragment and vertex shader capabilities
	struct GP2D_API GeometryShader : public BaseShaderType
	{
	private:
		UINT mp_Program;

		UINT mp_VertexShader;
		UINT mp_FragmentShader;

		std::string m_Name;
		std::string m_VertexShaderCode;
		std::string m_FragmentShaderCode;

		// position  member of Vertex
		INT mp_Position;
		// uvCoord  member of Vertex
		INT mp_UVPosition;

		bool ParseCode(std::string code, std::string *pVertCode, std::string *pFragCode);
	public:

		GeometryShader(std::string name, std::string fullFilePath);
		virtual void UpdateVertexData(
			IPipeline* pPipeline,
			UINT vertexBufferName,
			UINT pVertexArray,
			const Math::Vertex2D* pVertexBuffer,
			int count) override;

		virtual int Compile(IPipeline* pPipeline) override;
		
		virtual void Release() override;

		virtual UINT GetProgram() override;
		virtual std::string GetName() override;
	};
}