#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/Shader/BaseShaderType.h"
#include "GP2D/Math/Vertex2D.h"
#include <string>

namespace GP2D::Shader
{
	// The default shader used for most objects that provides fragment and vertex shader capabilities
	struct GP2D_API GeometryShader : public BaseShaderType
	{
	private:
		GP2D_UINT mp_Program;

		GP2D_UINT mp_VertexShader;
		GP2D_UINT mp_FragmentShader;

		std::string m_Name;
		std::string m_VertexShaderCode;
		std::string m_FragmentShaderCode;

		// position  member of Vertex
		GP2D_INT mp_Position;
		// uvCoord  member of Vertex
		GP2D_INT mp_UVPosition;

		bool ParseCode(std::string code, std::string *pVertCode, std::string *pFragCode);
	public:

		GeometryShader(std::string name, std::string fullFilePath);
		virtual void UpdateVertexData(
			IPipeline* pPipeline,
			GP2D_UINT vertexBufferName,
			GP2D_UINT pVertexArray,
			const Math::Vertex2D* pVertexBuffer,
			int count) override;

		virtual int Compile(IPipeline* pPipeline) override;
		
		virtual void Release() override;

		virtual GP2D_UINT GetProgram() override;
		virtual std::string GetName() override;
	};
}