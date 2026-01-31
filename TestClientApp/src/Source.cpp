#include "GP2D/Window/Window.h"
#include "GP2D/GenericPipeline.h"
#include "GP2D/ShaderType/GeometryShader.h"
#include "GP2D/Mesh/Mesh.h"

#include <exception>


enum
{
	TESTPROJECT_BASE_SHADER = 0,
	//TESTPROJECT_TILEMAP_SHADER = 1,
	//TESTPROJECT_PLAYER_SHADER = 2,
	//TESTPROJECT_TEXTURE_SHADER = 3
};

GraphicsPipeline2D::Window::Window g_Window;
GraphicsPipeline2D::GenericPipeline g_Pipeline;

void RegisterShaders()
{
	// - Add shaders(order dependent) -
	auto pShader = new GraphicsPipeline2D::ShaderType::GeometryShader("DefaultShader", "Shaders/DefaultShader.shader"); // Create the shader TESTPROJECT_BASE_SHADER
	pShader->UpdateUniformPropertiesCallback = [](GraphicsPipeline2D::ShaderType::BaseShaderType* shader) // Set the callback
	{
		GLint loc = glGetUniformLocation(shader->GetProgram(), "ShadeColor");
		if (loc != -1)
			glUniform4f(loc, 1, 1, 1, 1);

		GraphicsPipeline2D::Window::Window::TryPrintGlError(shader->GetName().append("failed to read shader uniform location; ").c_str());
	};
	g_Pipeline.Shaders.RegisterShader(pShader); // Register it

	//RegisterShader(new ShaderTypes::ShaderType("TilemapShader", "Shaders/TilemapShader.shader", new Shaders::TilemapShaderInformation())); // GP2D_TILEMAP_SHADER
	//RegisterShader(new ShaderTypes::ShaderType("PlayerShader", "Shaders/PlayerShader.shader", new Shaders::ShaderInformation())); // GP2D_PLAYER_SHADER
	//// TODO: Actually send texture to shader
	//RegisterShader(new ShaderTypes::ShaderType("TextureShader", "Shaders/TextureShader.shader", new Shaders::TextureShaderInformation())); // GP2D_TEXTURE_SHADER
}

int main()
{
	fprintf(stdout, glfwGetVersionString());
	fprintf(stdout, "\n");

	g_Window = {};
	g_Window.s_Properties.DefaultWidth = 526;
	g_Window.s_Properties.DefaultHeight = 526;
	g_Window.s_Properties.ShouldStartFullScreen = false;
	g_Window.s_Properties.Title = "My Test";
	g_Window.s_Properties.BackgroundColor = { .5,.5,1,1 };
	
	GLFWwindow* pWindow = g_Window.Initialize();
	if (pWindow == nullptr)
	{
		fprintf(stderr, "Fatal error: failed to initialize opengl!\n");
		throw std::exception();
	}

	// Register shaders
	RegisterShaders();
	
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
		0, 3, TESTPROJECT_BASE_SHADER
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