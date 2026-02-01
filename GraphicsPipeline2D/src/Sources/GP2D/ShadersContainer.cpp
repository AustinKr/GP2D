#include "GP2D/ShadersContainer.h"
#include "GP2D/Window/Window.h"
#include <fstream>

namespace GraphicsPipeline2D
{
	ShadersContainer::ShadersContainer() : m_ShaderObjects{} {/*nothing*/ }
	void ShadersContainer::Release()
	{
		// Release shaders
		for (Shader::BaseShaderType* pShaderObject : m_ShaderObjects) // Loops through all shader objects
		{
			pShaderObject->Release(); // Delete memory and Detach from program
		}
		m_ShaderObjects.clear();
	}

	ShadersContainer::SHADERS_CONTAINER::iterator ShadersContainer::GetBegin()
	{
		return m_ShaderObjects.begin();
	}
	ShadersContainer::SHADERS_CONTAINER::iterator ShadersContainer::GetEnd()
	{
		return m_ShaderObjects.end();
	}

	void ShadersContainer::RegisterShader(Shader::BaseShaderType* pShader)
	{
		m_ShaderObjects.push_back(pShader);
	}
	int ShadersContainer::CompileShaderFromCode(GLuint* ppShader, GLenum shaderType, const char* pShaderCode)
	{
		// TODO: Have this return the error message

		// Create the shader
		*ppShader = glCreateShader(shaderType);
		if (*ppShader == 0)
			return -1;
		glShaderSource(*ppShader, 1, &pShaderCode, NULL);
		glCompileShader(*ppShader);

		// Check for compile errors
		GLint compileStatus = 0;
		glGetShaderiv(*ppShader, GL_COMPILE_STATUS, &compileStatus);
		if (compileStatus != GL_FALSE)
			return IPipeline::GP_SUCCESS;

		// Get the length of the message
		GLint infoLogLength = 0;
		glGetShaderiv(*ppShader, GL_INFO_LOG_LENGTH, &infoLogLength);

		// Get the string and print to console
		GLchar* pInfoLog = NULL;
		if (infoLogLength != 0)
		{
			pInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			glGetShaderInfoLog(*ppShader, infoLogLength, NULL, pInfoLog);
			if (pInfoLog != NULL)
				fprintf(stderr, pInfoLog);
			fprintf(stderr, "\n");
		}
		Window::Window::TryPrintGlError();

		return -1;
	}

	void ShadersContainer::LoadShaderCodeFromFile(const char* pFullFilePath, const char** ppOutShaderCode)
	{
		std::ifstream inputStream(pFullFilePath, std::ios::binary);
		if (!inputStream.is_open())
			throw std::invalid_argument("Invalid file path!");
		// Input stream is open- in other words, a file was found

		// Compute the filesize
		std::streampos fileSize = inputStream.tellg(); // Start position
		inputStream.seekg(0, std::ios::end); // Seek to the end
		fileSize = inputStream.tellg() - fileSize;
		inputStream.seekg(0);
		if (fileSize <= 0)
			throw std::exception("File size was less than 1!");

		// Finally, read the file data
		*ppOutShaderCode = new char[fileSize];
		inputStream.read((char*)*ppOutShaderCode, sizeof(char) * fileSize);
		//	throw std::exception(("Could not read file! " + std::to_string(inputStream.gcount())).c_str());
		inputStream.close();
	}

	void ShadersContainer::TryUpdateBuiltinUniformProperties(Shader::BaseShaderType* pShader)
	{
		double time = glfwGetTime();
		
		pShader->PropertyManager.TrySetUniform("builtin_Time", [&](GLint loc) {glUniform2f(loc, time, 0); }); // TODO: second value for shader time should be delta time

		glGetError(); // Clear any errors
	}

	GLint ShadersContainer::TryEnableVertexAttribute(GLuint program, const char* const pName, GLint size, GLenum type, GLsizei stride, const void* pAttribute)
	{
		GLint location = glGetAttribLocation(program, pName);

		if (location == -1)
		{
			Window::Window::TryPrintGlError(std::string("failed to find location of shader attribute: ").append(pName).append("\n").c_str());
			return IPipeline::GP_FAILURE;
		}
		glEnableVertexAttribArray(location); // Enable the attribute to be accessed and used for rendering
		glVertexAttribPointer(location, size, type, GL_FALSE, stride, pAttribute);
		return location;
	}
}