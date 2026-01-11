#include "GP2D/GenericPipeline.h"
#include "GP2D/Window.h"
#include "GP2D/ShaderType/GeometryShader.h"
//#include "GP2D/Shaders/TextureShaderInformation.h"
//#include "GP2D/Shaders/TilemapShaderInformation.h"
#include <fstream>

namespace GraphicsPipeline2D
{
	const int GenericPipeline::MAX_GL_ERRORS = 10;
	
	GenericPipeline::GenericPipeline() : m_VertexBufferName(0), mp_VertexArray(0) /*ActiveCamera{},*/
	{
		/*nothing*/
	}

	int GenericPipeline::CompileShaders()
	{
		int failedCount = IPipeline::GP_SUCCESS;
		for (auto iter = Shaders.GetBegin(); iter != Shaders.GetEnd(); iter++)
		{
			if ((*iter)->Compile(this) == IPipeline::GP_SUCCESS)
				continue;
			fprintf(stderr, ("Shader object failed to compile: " + (*iter)->GetName() + "\n reason: ").c_str());
			Window::TryPrintGlError(); // TODO: This may be redundant due to the window error callback
			failedCount++;
		}
		return failedCount;
	}

	void GenericPipeline::Initialize()
	{
		// Create the vertex buffer that will be used for the shaders
		glGenBuffers(1, &m_VertexBufferName); // use bufferName = glGet(GL_ARRAY_BUFFER) to get the buffer name

		// Generate the array that will be used to draw triangles
		glGenVertexArrays(1, &mp_VertexArray);

		// TODO: Make it so that the user of the library may register shaders externally
		// - Add shaders(order dependent) -
		auto pShader = new ShaderType::GeometryShader("DefaultShader", "Shaders/DefaultShader.shader");
		//pShader->Properties.RegisterProperty("color", );
		Shaders.RegisterShader(pShader);

		//Shaders.RegisterShader(new ShaderType::GeometryShader("DefaultShader", "Shaders/DefaultShader.shader", new ShaderInformation::ShaderInformation())); // GP2D_BASE_SHADER
		//RegisterShader(new ShaderTypes::ShaderType("TilemapShader", "Shaders/TilemapShader.shader", new Shaders::TilemapShaderInformation())); // GP2D_TILEMAP_SHADER
		//RegisterShader(new ShaderTypes::ShaderType("PlayerShader", "Shaders/PlayerShader.shader", new Shaders::ShaderInformation())); // GP2D_PLAYER_SHADER
		//// TODO: Actually send texture to shader
		//RegisterShader(new ShaderTypes::ShaderType("TextureShader", "Shaders/TextureShader.shader", new Shaders::TextureShaderInformation())); // GP2D_TEXTURE_SHADER

		// - Compile -
		int shadersErrorCode = CompileShaders();
		if (shadersErrorCode != IPipeline::GP_SUCCESS)
		{
			fprintf(stderr, std::string("GenericPipeline::CompileShaders failed!  Returned code: ").append(std::to_string(shadersErrorCode)).append("\n").c_str());
			throw std::exception("Failed to compile shaders!");
		}
	}

	void GenericPipeline::RenderScene() // TODO: Print errors when information is missing!
	{
		for (auto iter = Hierarchy.GetBegin(); iter != Hierarchy.GetEnd(); iter++)
		{
			//TODO: Cameras will sort meshes based on distance

			for (auto meshIter = iter->begin(); meshIter != iter->end(); meshIter++)
			{
				meshIter->second->Render(this, m_VertexBufferName, mp_VertexArray);
				Window::TryPrintGlError("Failed to render mesh\n");
			}
		}
	}

	void GenericPipeline::Release()
	{
		Hierarchy.Release();
		Shaders.Release();

		glDeleteBuffers(1, &m_VertexBufferName); // Not really needed

		// Not really necessary
		glDeleteVertexArrays(1, &mp_VertexArray);
		mp_VertexArray = -1;
	}
}