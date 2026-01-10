#pragma once
#include "Math/math.h"
#include "Graphics/Mesh/IMesh.h"
#include "Graphics/Texture.h"
#include <vector>

namespace GraphicsPipeline2D::Mesh
{
	class Mesh : public IMesh
	{
	private:
		void TransformVertexCoordinates(IGraphicsPipeline* pPipeline, Math::Vertex2D buffer[3]);

	public:

		// Whether to draw the mesh
		bool IsActive;

		// This gets added to the vertex positions when rendering
		Math::float2 Origin;
		// This is multiplied with the vertex positions when rendering
		Math::float2 Scale;

		// The vertices in the mesh
		std::vector<Math::Vertex2D> Vertices;
		// Every 3 are the indices of each vertex(in Vertices) of a triangle
		std::vector<int> Triangles;
		// Note: all shaders here are expected to inherit  Shader
		// 1st: Head of triangle;
		// 2nd: count; 
		// 3rd: shader
		std::vector<int> Shaders;

		// If true, transforms vertex coordinates from world space; if false, transforms the vertex coordinate from screen space
		bool UseWorldCoordinates;
		// The texture(optional)
		Texture Texture;
		// Color
		Math::float4 color;

		GRAPHICSPIPELINE2D_API Mesh(bool useWorldCoordinates = true);
		
		GRAPHICSPIPELINE2D_API virtual void Render(IGraphicsPipeline* pPipeline, GLuint vertexBufferName, GLuint pVertexArray) override;
		GRAPHICSPIPELINE2D_API virtual void Release() override;
	};
}