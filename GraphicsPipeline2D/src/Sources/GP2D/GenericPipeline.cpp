#include "GP2D/GenericPipeline.h"
#include "GP2D/Window/Window.h"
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
			fprintf(stderr, ("-error failed to compile shader object: " + (*iter)->GetName() + "\n").c_str());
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

		// - Compile -
		int shadersErrorCode = CompileShaders();
		if (shadersErrorCode != IPipeline::GP_SUCCESS)
		{
			fprintf(stderr, std::string("-error GenericPipeline::CompileShaders failed -returned code ").append(std::to_string(shadersErrorCode)).append("\n").c_str());
			throw std::exception("Failed to compile shaders!");
		}
	}

	void GenericPipeline::RenderScene()
	{
		for (auto iter = Hierarchy.GetBegin(); iter != Hierarchy.GetEnd(); iter++)
		{
			//TODO: Cameras will sort meshes based on distance

			for (auto meshIter = iter->begin(); meshIter != iter->end(); meshIter++)
			{
				if (meshIter->second->Render(this, m_VertexBufferName, mp_VertexArray))
					continue;
				fprintf(stderr, "-error failed to render mesh\n");
				meshIter->second->IsActive = false;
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