#include "GP2D/Pipeline/Window/Window.h"
#include "GP2D/Pipeline/GenericPipeline.h"
#include "GP2D/Pipeline/Shader/GeometryShader.h"
#include "GP2D/Pipeline/Mesh/Mesh.h"

#include "GP2D/GUI/Hierarchy.h"
#include "GP2D/GUI/Components/SpriteComponent.h"
#include "GP2D/GUI/Components/Button/ButtonComponent.h"

#include <exception>

#define GLFW_INCLUDE_NONE
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <thread>

//enum
//{
//	TESTPROJECT_RENDER_LAYER_BACKGROUND = 0,
//	TESTPROJECT_RENDER_LAYER_GUI = 1,
//};
//
//enum
//{
//	TESTPROJECT_BASE_SHADER = 0,
//	TESTPROJECT_TEXTURE_SHADER = 1,
//	//TESTPROJECT_TILEMAP_SHADER = 2,
//	//TESTPROJECT_PLAYER_SHADER = 3,
//};

GLFWwindow* gp_Window;

using namespace GP2D::Pipeline;

void CreateTextures()
{
	// TODO: For a real client app, resources should be inside APP DATA directory NOT SOLUTION directory
	
	GP2D::Pipeline::GenericPipeline::s_Textures.RegisterTexture(
		"test_image",
		GP2D::Pipeline::Texture::BitmapTexture::LoadBMPTextureFromFile(SOLUTION_DIR"TestClientApp\\Resources\\TestImage.bmp"));

	GP2D::Pipeline::GenericPipeline::s_Textures.RegisterTexture(
		"ui_default_background",
		GP2D::Pipeline::Texture::BitmapTexture::LoadBMPTextureFromFile(SOLUTION_DIR"TestClientApp\\Resources\\default_background.bmp"));

	GP2D::Math::Int2 size = { 10, 15 };
	unsigned int* pData = new unsigned int[size.X * size.Y];
	for (int i = 0; i < size.X; i++)
	{
		for (int j = 0; j < size.Y; j++)
		{
			pData[i + j * size.X] = 0xff00ff00; // green in RGBA using little-endian(LSB)
		}
	}

	GP2D::Pipeline::GenericPipeline::s_Textures.RegisterTexture(
		"generated_image_test", Texture::BitmapTexture(reinterpret_cast<unsigned char*>(pData), sizeof(unsigned int) * 8, size));
}

void RegisterShaders()
{
	// - Add shaders(order dependent) -
	 // Create the shader
	auto pNewShader = new GP2D::Pipeline::Shader::GeometryShader("DefaultShader", SOLUTION_DIR "\\GP2D\\src\\Shaders\\DefaultShader.shader");
	pNewShader->UpdatePropertiesCallback = [](GP2D::Pipeline::Shader::BaseShaderType* pShader, void*) // Set the callback
	{
		INT loc = glGetUniformLocation(pShader->GetProgram(), "ShadeColor");
		glUniform4f(loc, 1, 1, 1, 1);

		GP2D::Pipeline::Window::Window::TryPrintGlError(std::string(pShader->GetName()).append("failed to read shader uniform location; ").c_str());
	};
	GP2D::Pipeline::GenericPipeline::s_Shaders.RegisterShader(pNewShader); // Register it TESTPROJECT_BASE_SHADER
	
	// TODO: Write a shader that can configure and use 'tiled' or 'sliced' textures (like with the Unity3D game engine)
	// Create the shader
	pNewShader = new GP2D::Pipeline::Shader::GeometryShader("TextureShader", SOLUTION_DIR "\\GP2D\\src\\Shaders\\TextureShader.shader");
	pNewShader->UpdatePropertiesCallback = [](GP2D::Pipeline::Shader::BaseShaderType* pShader, void* pExtraData)
	{
		// Parse extra data
		const char* textureName = "ui_default_background";
		if (pExtraData != nullptr)
			textureName = static_cast<const char*>(pExtraData);

		// Set properties
		INT loc = glGetUniformLocation(pShader->GetProgram(), "ShadeColor");
		glUniform4f(loc, 1, 1, 1, 1);
		pShader->PropertyManager.TrySetTexture(textureName, "MyTexture");

		// print errors
		GP2D::Pipeline::Window::Window::TryPrintGlError(std::string(pShader->GetName()).append(": failed to read shader uniform location; ").c_str());

	};
	GP2D::Pipeline::GenericPipeline::s_Shaders.RegisterShader(pNewShader); // TESTPROJECT_TEXTURE_SHADER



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
	Mesh::Mesh* pMesh = new Mesh::Mesh();
	pMesh->Scale = { 0.2f, 0.2f };
	pMesh->Vertices = {
		{{0, 0}, {0, 0}},
		{{1, 2}, {0, .5}},
		{{2, 0}, {1, 0}} };
	pMesh->Triangles = {
		0, 1, 2
	};
	pMesh->Shaders = {
		{0, 3, "DefaultShader"}
	};
	GenericPipeline::s_Hierarchy.GetLayer(GenericPipeline::s_Hierarchy.FindLayer("Background")).RegisterMesh(pMesh); // TESTPROJECT_RENDER_LAYER_BACKGROUND

	//Create another mesh
	pMesh = new Mesh::Mesh(true, (void*)"test_image");
	pMesh->Origin = { -0.5f, -.2f };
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
		{ 0, 6, "TextureShader" }
	};
	GenericPipeline::s_Hierarchy.GetLayer(GenericPipeline::s_Hierarchy.FindLayer("Background")).RegisterMesh(pMesh); // TESTPROJECT_RENDER_LAYER_BACKGROUND
	//Create yet another mesh
	pMesh = new Mesh::Mesh(true, (void*)"generated_image_test");
	pMesh->Origin = { -0.7f, -.6f };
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
		{ 0, 6, "TextureShader" }
	};
	GenericPipeline::s_Hierarchy.GetLayer(GenericPipeline::s_Hierarchy.FindLayer("Background")).RegisterMesh(pMesh);

	// Create gui
	unsigned int guiLayerID = GenericPipeline::s_Hierarchy.FindLayer("GUI"); //TESTPROJECT_RENDER_LAYER_GUI
	auto myParentUID = GP2D::GUI::Hierarchy::sp_ActiveInstance->RegisterElement(GP2D::GUI::Element(true))
		.SetTransform({ {.5f,.6f} }, { {0.5f,0.5f } })
		.RegisterComponent(new GP2D::GUI::Components::SpriteComponent(nullptr, "TextureShader", guiLayerID))
		.GetIdentifier();
	auto myElement = GP2D::GUI::Hierarchy::sp_ActiveInstance->RegisterElement(GP2D::GUI::Element(true), myParentUID)
		.SetTransform({ {.1f,.1f} }, { {0.8f,0.8f } })
		.RegisterComponent(new GP2D::GUI::Components::SpriteComponent(nullptr, "TextureShader", guiLayerID));

	auto pButtonComp = new GP2D::GUI::Components::Button::ButtonComponent();
	GP2D::GUI::Hierarchy::sp_ActiveInstance->RegisterElement(GP2D::GUI::Element(true))
		.SetTransform({ {-500, -400}, false, GP2D::GUI::ALIGNMENT_RIGHT | GP2D::GUI::ALIGNMENT_TOP }, { {50, 50}, false })
		.RegisterComponent(pButtonComp)
		.RegisterComponent(new GP2D::GUI::Components::SpriteComponent(nullptr, "TextureShader", guiLayerID));
		
	pButtonComp->ButtonEventHandler.Subscribe({
		[](GP2D::GUI::Components::Button::ButtonEventData, GP2D::Pipeline::Window::WindowEvents::MOUSE_BUTTON_ARGS)
		{
			fprintf(stdout, "hello from button\n");
		}
		});
}

void InitializeGame()
{
	glfwMakeContextCurrent(gp_Window);

	CreateTextures();
	RegisterShaders();

	// Create the pipeline
	GP2D::Pipeline::GenericPipeline::s_Instance.Initialize();
	GP2D::GUI::Hierarchy::sp_ActiveInstance = new GP2D::GUI::Hierarchy();
	GP2D::Pipeline::GenericPipeline::s_Hierarchy.InsertLayer(0, { "Background" });//TESTPROJECT_RENDER_LAYER_BACKGROUND
	GP2D::Pipeline::GenericPipeline::s_Hierarchy.InsertLayer(1, { "GUI" }); // TESTPROJECT_RENDER_LAYER_GUI always the foreground but only for gui

	CreateScene();

	// Game loop
	glfwSwapInterval(1);
	while (!glfwWindowShouldClose(gp_Window))
	{
		// Could just use glfwGetFrameBufferSize 
		// Update the viewport to the same size as the buffer so the window coordinates are correctly computed
		glViewport(0, 0, GP2D::Pipeline::GenericPipeline::s_ActiveCamera.GetScreenSize().X, GP2D::Pipeline::GenericPipeline::s_ActiveCamera.GetScreenSize().Y);
		glClear(GL_COLOR_BUFFER_BIT);

		GP2D::Pipeline::GenericPipeline::s_Instance.RenderScene();

		glfwSwapBuffers(gp_Window);
	}
}

int main()
{
	fprintf(stdout, glfwGetVersionString());
	fprintf(stdout, "\n");

	CreateGP2DWindow();

	// Create game thread
	glfwMakeContextCurrent(NULL);
	std::thread gameThread(InitializeGame);

	// Process events (sleep)
	GP2D::Pipeline::Window::Window::ProcessEvents();

	// Release
	if (gameThread.joinable())
		gameThread.join();
	GP2D::GUI::Hierarchy::sp_ActiveInstance->Release();
	GP2D::Pipeline::GenericPipeline::s_Instance.Release();
	GP2D::Pipeline::Window::Window::Destroy();
	GP2D::Pipeline::Window::Window::TerminateGLFW();
}