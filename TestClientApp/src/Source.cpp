#include "GP2D/Window.h"
#include "GP2D/GenericPipeline.h"
#include "GP2D/Mesh/Mesh.h"

#include <exception>

GraphicsPipeline2D::Window g_Window;
GraphicsPipeline2D::GenericPipeline g_Pipeline;

int main()
{
	fprintf(stdout, glfwGetVersionString());
	fprintf(stdout, "\n");

	g_Window = {};
	g_Window.DefaultWidth = 526;
	g_Window.DefaultHeight = 526;
	g_Window.ShouldStartFullScreen = false;
	g_Window.Title = "My Test";
	g_Window.BackgroundColor = { .5,.5,1,1 };
	
	GLFWwindow* pWindow = g_Window.Initialize();
	if (pWindow == nullptr)
	{
		fprintf(stderr, "Fatal error: failed to initialize opengl!\n");
		throw std::exception();
	}

	// Create the pipeline
	g_Pipeline.Initialize();
	g_Pipeline.Hierarchy.InsertLayer(0, { "Background" });

	// Create a mesh
	GraphicsPipeline2D::Mesh::Mesh *pMesh = new GraphicsPipeline2D::Mesh::Mesh();
	pMesh->Scale = { 0.2f, 0.2f };
	pMesh->Vertices = {
		{{0, 0}, {0, 0}},
		{{1, 2}, {0, .5}},
		{{2, 0}, {1, 0}} };
	pMesh->Triangles = {
		0, 1, 2
	};
	pMesh->Shaders = {
		0, 1, GraphicsPipeline2D::GenericPipeline::GP2D_BASE_SHADER
	};
	g_Pipeline.Hierarchy.GetLayer(0).RegisterMesh(pMesh);

	// Game loop
	while (!glfwWindowShouldClose(pWindow))
	{
		glClear(GL_COLOR_BUFFER_BIT);

		g_Pipeline.RenderScene();

		g_Window.ProcessEvents();
	}

	g_Pipeline.Release();
	g_Window.TerminateGLFW();
}