#include "Graphics/Window.h"
#include <exception>

GraphicsPipeline2D::Window g_Window;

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

	while (!glfwWindowShouldClose(pWindow))
	{
		glClear(GL_COLOR_BUFFER_BIT);

		g_Window.ProcessEvents();
	}
	g_Window.TerminateGLFW();
}