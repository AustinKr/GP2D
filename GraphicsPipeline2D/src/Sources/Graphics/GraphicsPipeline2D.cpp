#include "Graphics/GraphicsPipeline2D.h"
#include "Graphics/Window.h"
#include "Graphics/ShaderType/GeometryShader.h"
#include "Graphics/ShaderInformation/ShaderInformation.h"
//#include "Graphics/Shaders/TextureShaderInformation.h"
//#include "Graphics/Shaders/TilemapShaderInformation.h"
#include <fstream>

namespace GraphicsPipeline2D
{
	const int GraphicsPipeline2D::MAX_GL_ERRORS = 10;

	GraphicsPipeline2D::GraphicsPipeline2D() : m_VertexBufferName(0), mp_VertexArray(0), m_Layers{}, /*ActiveCamera{},*/ m_AllShaderObjects{}, m_UniformVariableLocations{}
	{
		/*nothing*/
	}

	int GraphicsPipeline2D::CompileShaders()
	{
		int failedCount = IGraphicsPipeline::GP_SUCCESS;
		for (ShaderType::IShaderType* pShaderObject : m_AllShaderObjects)
		{
			if (pShaderObject->Compile(this) == IGraphicsPipeline::GP_SUCCESS)
				continue;
			fprintf(stderr, ("Shader object failed to compile: " + pShaderObject->GetName() + "\n reason: ").c_str());
			Window::TryPrintGlError(); // TODO: This may be redundant due to the window error callback
			failedCount++;
		}
		return failedCount;
	}

	void GraphicsPipeline2D::InsertLayer(int index, RenderLayer& rLayer)
	{
		m_Layers.insert(m_Layers.begin() + index, rLayer);
	}
	void GraphicsPipeline2D::InsertLayer(int index, RenderLayer&& rLayer)
	{
		m_Layers.insert(m_Layers.begin() + index, rLayer);
	}
	RenderLayer& GraphicsPipeline2D::GetLayer(int index)
	{
		return m_Layers.at(index);
	}
	int GraphicsPipeline2D::GetLayersCount()
	{
		return m_Layers.size();
	}

	std::string GraphicsPipeline2D::LoadShaderCodeFromFile(const char* fullFilePath)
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

	void GraphicsPipeline2D::RegisterShader(ShaderType::IShaderType* pShader)
	{
		m_AllShaderObjects.push_back(pShader);
	}
	int GraphicsPipeline2D::CompileShaderFromCode(GLuint* ppShader, GLenum shaderType, const char* pShaderCode)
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
			return IGraphicsPipeline::GP_SUCCESS;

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

	GLint GraphicsPipeline2D::TryEnableVertexAttribute(GLuint program, const char* const pName, GLint size, GLenum type, GLsizei stride, const void* pAttribute)
	{
		GLint location = glGetAttribLocation(program, pName);

		if (location == -1)
		{
			Window::TryPrintGlError(std::string("failed to find location of shader attribute: ").append(pName).append("\n").c_str());
			return -1;
		}
		glEnableVertexAttribArray(location); // Enable the attribute to be accessed and used for rendering
		glVertexAttribPointer(location, size, type, GL_FALSE, stride, pAttribute);
		return location;
	}
	int GraphicsPipeline2D::UpdateUniformLocation(int program, std::string name)
	{
		GLint loc = glGetUniformLocation(program, name.c_str());
		if (m_UniformVariableLocations.contains(name))
			m_UniformVariableLocations.at(name) = loc;
		else
			m_UniformVariableLocations.insert(std::make_pair(name, loc));

		if (loc == -1)
		{
			Window::TryPrintGlError(std::string("failed to find location of uniform shader variable: ").append(name).append("\n").c_str());
			return -1;
		}
		Window::TryPrintGlError();
		return 1;
	}
	GLint GraphicsPipeline2D::GetUniformLocation(std::string name)
	{
		if (m_UniformVariableLocations.contains(name))
			return m_UniformVariableLocations.at(name);
		return -1;
	}

	void GraphicsPipeline2D::Initialize()
	{
		// Create the vertex buffer that will be used for the shaders
		glGenBuffers(1, &m_VertexBufferName); // use bufferName = glGet(GL_ARRAY_BUFFER) to get the buffer name

		// Generate the array that will be used to draw triangles
		glGenVertexArrays(1, &mp_VertexArray);

		// TODO: Make it so that the user of the library may register shaders externally
		// - Add shaders(order dependent) -
		RegisterShader(new ShaderType::GeometryShader("DefaultShader", "Shaders/DefaultShader.shader", new ShaderInformation::ShaderInformation())); // GP2D_BASE_SHADER
		//RegisterShader(new ShaderTypes::ShaderType("TilemapShader", "Shaders/TilemapShader.shader", new Shaders::TilemapShaderInformation())); // GP2D_TILEMAP_SHADER
		//RegisterShader(new ShaderTypes::ShaderType("PlayerShader", "Shaders/PlayerShader.shader", new Shaders::ShaderInformation())); // GP2D_PLAYER_SHADER
		//// TODO: Actually send texture to shader
		//RegisterShader(new ShaderTypes::ShaderType("TextureShader", "Shaders/TextureShader.shader", new Shaders::TextureShaderInformation())); // GP2D_TEXTURE_SHADER

		// - Compile -
		int shadersErrorCode = CompileShaders();
		if (shadersErrorCode != IGraphicsPipeline::GP_SUCCESS)
		{
			fprintf(stderr, std::string("GraphicsPipline::CompileShaders failed!  Returned code: ").append(std::to_string(shadersErrorCode)).append("\n").c_str());
			throw std::exception("Failed to compile shaders!");
		}
	}

	void GraphicsPipeline2D::RenderScene() // TODO: Print errors when information is missing!
	{
		for (auto& layer : m_Layers)
		{
			//TODO: Cameras will sort meshes based on distance

			for (auto meshIter = layer.begin(); meshIter != layer.end(); meshIter++)
			{
				meshIter->second->Render(this, m_VertexBufferName, mp_VertexArray);
				Window::TryPrintGlError("Failed to render mesh\n");
			}
		}
	}

	void GraphicsPipeline2D::Release()
	{
		// Release all mesh data
		for (RenderLayer& layer : m_Layers)
		{
			for (auto meshIter = layer.begin(); meshIter != layer.end(); meshIter++)
			{
				meshIter->second->Release();
			}
		}
		m_Layers.clear();

		// Release shaders
		for (ShaderType::IShaderType* pShaderObject : m_AllShaderObjects) // Loops through all shader objects
		{
			pShaderObject->Release(); // Delete memory and Detach from program
		}
		m_AllShaderObjects.clear();

		glDeleteBuffers(1, &m_VertexBufferName); // Not really needed

		// Not really necessary
		glDeleteVertexArrays(1, &mp_VertexArray);
		mp_VertexArray = -1;
	}
}