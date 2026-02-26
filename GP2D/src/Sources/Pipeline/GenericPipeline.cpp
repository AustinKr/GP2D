#include "GP2D/Pipeline/GenericPipeline.h"
#include "GP2D/Pipeline/Window/Window.h"
#include "GP2D/Pipeline/Window/WindowEvents.h"
#include "GP2D/Pipeline/Shader/GeometryShader.h"

#include "glFramework.h"

#include <fstream>

namespace GP2D::Pipeline
{
	const int GenericPipeline::MAX_GL_ERRORS = 10;

	UINT GenericPipeline::sm_VertexBufferName = {};
	UINT GenericPipeline::smp_VertexArray = {};
	GenericPipeline GenericPipeline::s_Instance = {};
	RenderHierarchy GenericPipeline::s_Hierarchy = {};
	ShadersContainer GenericPipeline::s_Shaders = {};
	TexturesRegistry GenericPipeline::s_Textures = {};
	Camera GenericPipeline::s_ActiveCamera = {};
	
	int GenericPipeline::CompileShaders()
	{
		int failedCount = IPipeline::GP_SUCCESS;
		for (auto iter = s_Shaders.GetBegin(); iter != s_Shaders.GetEnd(); iter++)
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
		// TODO: Add default shaders with reserved spots

		// Create the vertex buffer that will be used for the shaders
		glGenBuffers(1, &sm_VertexBufferName); // use bufferName = glGet(GL_ARRAY_BUFFER) to get the buffer name

		// Generate the array that will be used to draw triangles
		glGenVertexArrays(1, &smp_VertexArray);

		// - Compile -
		int shadersErrorCode = CompileShaders();
		if (shadersErrorCode != IPipeline::GP_SUCCESS)
		{
			fprintf(stderr, std::string("-error GenericPipeline::CompileShaders failed -returned code ").append(std::to_string(shadersErrorCode)).append("\n").c_str());
			throw std::exception("Failed to compile shaders!");
		}

		// Subscribe to set camera to screen
		int width, height;
		glfwGetFramebufferSize(Window::Window::sp_Window, &width, &height);
		s_ActiveCamera.Resize(width, height);
		Window::WindowEvents::s_ScreenResizeEventHandler.Subscribe([](Window::WindowEvents::SCREEN_RESIZE_ARGS args) 
		{
			s_ActiveCamera.Resize(args.first, args.second); // TODO: I dont think this isn't guaranteed to be invoked first
		});
	}

	void GenericPipeline::RenderScene()
	{
		for (auto iter = s_Hierarchy.GetBegin(); iter != s_Hierarchy.GetEnd(); iter++)
		{
			//TODO: Cameras will sort meshes based on distance

			for (auto meshIter = iter->begin(); meshIter != iter->end(); meshIter++)
			{
				if (meshIter->second->Render(this, sm_VertexBufferName, smp_VertexArray))
					continue;
				fprintf(stderr, "-error failed to render mesh\n");
				meshIter->second->IsActive = false;
			}
		}
	}

	void GenericPipeline::Release()
	{
		s_Hierarchy.Release();
		s_Shaders.Release();
		s_Textures.Release();

		glDeleteBuffers(1, &sm_VertexBufferName); // Not really needed

		// Not really necessary
		glDeleteVertexArrays(1, &smp_VertexArray);
		smp_VertexArray = -1;
	}
}