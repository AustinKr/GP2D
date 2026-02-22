#include "GP2D/Pipeline/Window/Window.h"
#include "GP2D/Pipeline/GenericPipeline.h"
#include "GP2D/Pipeline/Shader/GeometryShader.h"
#include "GP2D/Pipeline/Mesh/Mesh.h"

#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/GUI/Components/SpriteComponent.h"
//#include "GP2D/GUI/Components/Button/ButtonComponent.h"

#include <exception>

#define GLFW_INCLUDE_NONE
#include <GL/glew.h>
#include <GLFW/glfw3.h>

enum
{
	TESTPROJECT_BASE_SHADER = 0,
	TESTPROJECT_TEXTURE_SHADER = 1,
	//TESTPROJECT_TILEMAP_SHADER = 2,
	//TESTPROJECT_PLAYER_SHADER = 3,
};

GLFWwindow* gp_Window;

void CreateTextures()
{
	// TODO: For a real client app, resources should be inside APP DATA directory NOT SOLUTION directory

	GP2D::Pipeline::GenericPipeline::s_Textures.RegisterTexture(
		"test_image",
		GP2D::Pipeline::Texture::LoadBMPTextureFromFile(SOLUTION_DIR"TestClientApp\\Resources\\TestImage.bmp"));
}

void RegisterShaders()
{
	// - Add shaders(order dependent) -
	auto pNewShader = new GP2D::Pipeline::Shader::GeometryShader("DefaultShader", SOLUTION_DIR "\\GP2D\\src\\Shaders\\DefaultShader.shader"); // Create the shader TESTPROJECT_BASE_SHADER
	pNewShader->UpdatePropertiesCallback = [](GP2D::Pipeline::Shader::BaseShaderType* pShader) // Set the callback
	{
		pShader->PropertyManager.TrySetUniform("ShadeColor", [](GLint loc) { glUniform4f(loc, 1, 1, 1, 1); });

		GP2D::Pipeline::Window::Window::TryPrintGlError(pShader->GetName().append("failed to read shader uniform location; ").c_str());
	};
	GP2D::Pipeline::GenericPipeline::s_Shaders.RegisterShader(pNewShader); // Register it

	pNewShader = new GP2D::Pipeline::Shader::GeometryShader("TextureShader", SOLUTION_DIR "\\GP2D\\src\\Shaders\\TextureShader.shader"); // Create the shader TESTPROJECT_TEXTURE_SHADER
	pNewShader->UpdatePropertiesCallback = [](auto* pShader)
	{
		pShader->PropertyManager.TrySetUniform("ShadeColor", [](GLint loc) {glUniform4f(loc, 1, 1, 1, 1); });
		pShader->PropertyManager.TrySetTexture("test_image", "MyTexture");

		GP2D::Pipeline::Window::Window::TryPrintGlError(pShader->GetName().append(": failed to read shader uniform location; ").c_str());

	};
	GP2D::Pipeline::GenericPipeline::s_Shaders.RegisterShader(pNewShader); // GP2D_TEXTURE_SHADER

	//RegisterShader(new ShaderTypes::ShaderType("TilemapShader", "Shaders/TilemapShader.shader", new Shaders::TilemapShaderInformation())); // GP2D_TILEMAP_SHADER
	//RegisterShader(new ShaderTypes::ShaderType("PlayerShader", "Shaders/PlayerShader.shader", new Shaders::ShaderInformation())); // GP2D_PLAYER_SHADER
	
}

void CreateGP2DWindow()
{
	GP2D::Pipeline::Window::Window::s_Properties.DefaultWidth = 526;
	GP2D::Pipeline::Window::Window::s_Properties.DefaultHeight = 526;
	GP2D::Pipeline::Window::Window::s_Properties.ShouldStartFullScreen = false;
	GP2D::Pipeline::Window::Window::s_Properties.Title = "My Test";
	GP2D::Pipeline::Window::Window::s_Properties.BackgroundColor = { .5,.5,1,1 };

	gp_Window = GP2D::Pipeline::Window::Window::Initialize();
	if (gp_Window == nullptr)
	{
		fprintf(stderr, "Fatal error: failed to initialize opengl!\n");
		throw std::exception();
	}
}

void CreateScene()
{
	// Create a mesh
	GP2D::Pipeline::Mesh::Mesh* pMesh = new GP2D::Pipeline::Mesh::Mesh();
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
	GP2D::Pipeline::GenericPipeline::s_Hierarchy.GetLayer(0).RegisterMesh(pMesh);

	//Create another mesh
	pMesh = new GP2D::Pipeline::Mesh::Mesh();
	pMesh->Origin = { -0.1f, -.2f };
	pMesh->Scale = { 0.5f, 0.5f };
	pMesh->Vertices = {
		{{0, 0}, {0, 0}},
		{{1, 0}, {1, 0}},
		{{1, 1}, {1, 1}},
		{{0, 1}, {0, 1}} };
	pMesh->Triangles = {
		0, 1, 2,
		0, 2, 3
	};
	pMesh->Shaders = {
		0, 6, TESTPROJECT_TEXTURE_SHADER
	};
	GP2D::Pipeline::GenericPipeline::s_Hierarchy.GetLayer(0).RegisterMesh(pMesh);

	// Create gui
	GP2D::GUI::Hierarchy::sp_ActiveInstance->RegisterElement(GP2D::GUI::Element(NULL, true))
		.SetTransform({ {-0.49f,-0.2f} }, { {0.25f,0.25f } })
		.RegisterComponent(new GP2D::GUI::Components::SpriteComponent(" fix sprite component"));


	/*
	auto buttonElement = GP2D::GUI::Hierarchy::sp_ActiveInstance->RegisterElement(GP2D::GUI::Element(NULL, true));
	buttonElement.SetTransform({}, GP2D::GUI::Coordinate({ 1, 1 }, false));
	auto button = (GP2D::GUI::Components::Button::ButtonComponent*)buttonElement.RegisterComponent(new GP2D::GUI::Components::Button::ButtonComponent());;
	button->ButtonEventHandler.Subscribe( 
		{
		[](GP2D::GUI::Components::Button::ButtonEventData, GP2D::Window::WindowEvents::MOUSE_BUTTON_ARGS) {fprintf(stdout, "hello from button\n"); }
		});*/
}

int main()
{
	fprintf(stdout, glfwGetVersionString());
	fprintf(stdout, "\n");

	CreateGP2DWindow();

	CreateTextures();
	RegisterShaders();
	
	// Create the pipeline
	GP2D::Pipeline::GenericPipeline::s_Instance.Initialize();
	GP2D::GUI::Hierarchy::sp_ActiveInstance = new GP2D::GUI::Hierarchy();
	GP2D::Pipeline::GenericPipeline::s_Hierarchy.InsertLayer(0, { "Background" });

	CreateScene();

	// Game loop
	while (!glfwWindowShouldClose(gp_Window))
	{
		glClear(GL_COLOR_BUFFER_BIT);

		GP2D::Pipeline::GenericPipeline::s_Instance.RenderScene();

		GP2D::Pipeline::Window::Window::ProcessEvents();
	}

	// Release
	GP2D::GUI::Hierarchy::sp_ActiveInstance->Release();
	GP2D::Pipeline::GenericPipeline::s_Instance.Release();
	GP2D::Pipeline::Window::Window::Destroy();
	GP2D::Pipeline::Window::Window::TerminateGLFW();
}