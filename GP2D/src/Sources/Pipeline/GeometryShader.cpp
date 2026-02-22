#include "GP2D/Pipeline/Shader/GeometryShader.h"
#include "GP2D/Pipeline/GenericPipeline.h"
#include "GP2D/Pipeline/Window/Window.h"

#include "glFramework.h"

namespace GP2D::Pipeline::Shader
{
	bool GeometryShader::ParseCode(std::string code, std::string* pVertCode, std::string* pFragCode)
	{
		size_t startIndex = code.find("#VERTEX") + 8; // 8 characters in tag
		size_t endIndex= code.find("#ENDVERTEX");
		if (startIndex == std::string::npos || endIndex == std::string::npos)
			return false;
		*pVertCode = code.substr(startIndex, endIndex - startIndex);

		//code = code.substr(endIndex, code.length()); // Shorten the length to search for the fragment tags. Note: this would force there to be an order in which vertex comes before fragment
		startIndex = code.find("#FRAGMENT") + 10; // 10 characters in tag
		endIndex = code.find("#ENDFRAGMENT");
		if (startIndex == std::string::npos || endIndex == std::string::npos)
			return false;
		*pFragCode = code.substr(startIndex, endIndex - startIndex);

		return true;
	}

	GeometryShader::GeometryShader(std::string name, std::string fullFilePath) : m_Name(name), mp_VertexShader(0), mp_FragmentShader(0), mp_Program(NULL)
	{
		PropertyManager = {};

		// Load shaders' code
		
		const char* shaderCode = nullptr;
		ShadersContainer::LoadShaderCodeFromFile(std::string(fullFilePath).c_str(), &shaderCode);
		
		if (!ParseCode(shaderCode, &m_VertexShaderCode, &m_FragmentShaderCode))
		{
			fprintf(stderr, std::string("Failed to parse shader code!\n").append(GetName()).c_str());
#ifdef _DEBUG
			throw new std::exception("Failed to parse shader code!");
#endif
		}
		delete[](shaderCode);
	}

	void GeometryShader::UpdateVertexData(
		IPipeline* pPipeline,
		UINT vertexBufferName,
		UINT pVertexArray,
		const Math::Vertex2D* pVertexBuffer,
		int count)
	{
		GenericPipeline* pPipeline2D = (GenericPipeline*)pPipeline;
		
		// Set gl buffer data
		glBindBuffer(GL_ARRAY_BUFFER, vertexBufferName);
		glBufferData(GL_ARRAY_BUFFER, count * sizeof(Math::Vertex2D), pVertexBuffer, GL_STATIC_DRAW);
		Window::Window::TryPrintGlError();

		// Get the variables we know are contained in the now-linked program
		glBindVertexArray(pVertexArray);
		mp_Position = ShadersContainer::TryEnableVertexAttribute(mp_Program, "vPos", 2, GL_FLOAT, sizeof(Math::Vertex2D), (const void*)offsetof(Math::Vertex2D, pos));
		mp_UVPosition = ShadersContainer::TryEnableVertexAttribute(mp_Program, "vUvCoord", 3, GL_FLOAT, sizeof(Math::Vertex2D), (const void*)offsetof(Math::Vertex2D, uvCoord));
	}

	int GeometryShader::Compile(IPipeline* pPipeline)
	{
		int returnCodeA = IPipeline::GP_SUCCESS;
		int returnCodeB = IPipeline::GP_SUCCESS;
		// Shader code
		const char* vertexShaderCodeChar = m_VertexShaderCode.c_str();
		const char* fragmentShaderCodeChar = m_FragmentShaderCode.c_str();
		// Compile
		returnCodeA = ((GenericPipeline*)pPipeline)->s_Shaders.CompileShaderFromCode(&mp_VertexShader, GL_VERTEX_SHADER, vertexShaderCodeChar);
		returnCodeB = ((GenericPipeline*)pPipeline)->s_Shaders.CompileShaderFromCode(&mp_FragmentShader, GL_FRAGMENT_SHADER,fragmentShaderCodeChar);

		// Create the program
		mp_Program = glCreateProgram();
		// Link the shaders
		glAttachShader(mp_Program, mp_VertexShader);
		glAttachShader(mp_Program, mp_FragmentShader);
		glLinkProgram(mp_Program);

		// Release shaders
		glDetachShader(mp_Program, mp_FragmentShader);
		glDetachShader(mp_Program, mp_VertexShader);
		glDeleteShader(mp_FragmentShader);
		glDeleteShader(mp_VertexShader);

		// Create properties manager
		PropertyManager.SetProgram(mp_Program);
		
		Window::Window::TryPrintGlError(); // TODO: This may be redundant due to the window error callback

		// Check for link error
		INT param;
		glGetProgramiv(mp_Program, GL_LINK_STATUS, &param);
		if (param == false)
		{
			fprintf(stderr, "-error shader program failed to link\n");
			return -1;
		}
		return returnCodeA == -1 ? -1 : returnCodeB;
	}
	void GeometryShader::Release()
	{
		//PropertyManager.Release();

		glDeleteProgram(mp_Program);
		mp_Program = 0;

		delete(this);
	}
	
	UINT GeometryShader::GetProgram()
	{
		return mp_Program;
	}

	std::string GeometryShader::GetName()
	{
		return "Shader:"+ m_Name;
	}
}