#pragma once

namespace GraphicsPipeline2D
{
	// TODO: Maybe rename to IPipline
	// Provides the simple layout for very basic functions needed by the application to use shaders
	class IPipeline
	{
	private:
		// Create and compile shader code at runtime and create a program for each shader.
		/// <returns> The error code. 0 means it was successful </returns>
		virtual int CompileShaders() = 0;

	public:
		static const int GP_SUCCESS = 0;
		static const int GP_FAILURE = -1;

		// Generates buffers and calls all necessary functions
		virtual void Initialize() = 0;

		// Called every cycle to draw to the buffer with gl api
		virtual void RenderScene() = 0;

		// Clean up shaders
		virtual void Release() = 0;
	};
}