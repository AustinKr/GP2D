#include "GP2D/ShadersContainer.h"
#include "GP2D/Window.h"
#include <fstream>

namespace GraphicsPipeline2D
{
	ShadersContainer::ShadersContainer() : m_ShaderObjects{}, m_UniformVariableLocations{} {/*nothing*/ }
	void ShadersContainer::Release()
	{
		// Release shaders
		for (ShaderType::IShaderType* pShaderObject : m_ShaderObjects) // Loops through all shader objects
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

	void ShadersContainer::RegisterShader(ShaderType::IShaderType* pShader)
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
		Window::TryPrintGlError();

		return -1;
	}

	int ShadersContainer::UpdateUniformLocation(int program, std::string name)
	{
		GLint loc = glGetUniformLocation(program, name.c_str());
		if (m_UniformVariableLocations.contains(name))
			m_UniformVariableLocations.at(name) = loc;
		else
			m_UniformVariableLocations.insert(std::make_pair(name, loc));

		if (loc == -1)
		{
			Window::TryPrintGlError(std::string("failed to find location of uniform shader variable: ").append(name).append("\n").c_str());
			return IPipeline::GP_FAILURE;
		}
		Window::TryPrintGlError();
		return 1;
	}
	GLint ShadersContainer::GetUniformLocation(std::string name)
	{
		if (m_UniformVariableLocations.contains(name))
			return m_UniformVariableLocations.at(name);
		return IPipeline::GP_FAILURE;
	}

	GLint ShadersContainer::TryEnableVertexAttribute(GLuint program, const char* const pName, GLint size, GLenum type, GLsizei stride, const void* pAttribute)
	{
		GLint location = glGetAttribLocation(program, pName);

		if (location == -1)
		{
			Window::TryPrintGlError(std::string("failed to find location of shader attribute: ").append(pName).append("\n").c_str());
			return IPipeline::GP_FAILURE;
		}
		glEnableVertexAttribArray(location); // Enable the attribute to be accessed and used for rendering
		glVertexAttribPointer(location, size, type, GL_FALSE, stride, pAttribute);
		return location;
	}
	
	std::string ShadersContainer::LoadShaderCodeFromFile(const char* fullFilePath)
	{
		std::ifstream inputStream(fullFilePath, std::ios::binary);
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
		std::string dataString(fileSize, '\0');
		inputStream.read(&(dataString[0]), sizeof(char) * fileSize);
		//	throw std::exception(("Could not read file! " + std::to_string(inputStream.gcount())).c_str());
		inputStream.close();

		return dataString;
	}
}