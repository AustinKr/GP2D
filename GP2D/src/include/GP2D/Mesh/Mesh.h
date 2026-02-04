#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/Vertex2D.h"
#include "GP2D/Mesh/IMesh.h"
#include "GP2D/Texture.h"

#include "Math/math.h"

#include <vector>

namespace GP2D::Mesh
{
	class GP2D_API Mesh : public IMesh
	{
	private:
		void TransformVertexCoordinates(IPipeline* pPipeline, Vertex2D buffer[3]);

	public:

		// This gets added to the vertex positions when rendering
		Math::float2 Origin;
		// This is multiplied with the vertex positions when rendering
		Math::float2 Scale;

		// The vertices in the mesh
		std::vector<Vertex2D> Vertices;
		// Every 3 are the indices of each vertex(in Vertices) of a triangle
		std::vector<int> Triangles;
		// Note: all shaders here are expected to inherit  Shader
		// 1st: Head of first triangle;
		// 2nd: End of last triangle; 
		// 3rd: shader
		std::vector<int> Shaders;

		// If true, transforms vertex coordinates from world space; if false, transforms the vertex coordinate from screen space
		bool UseWorldCoordinates;
		// Color
		Math::float4 color; // TODO: This can probably be deleted

		Mesh(bool useWorldCoordinates = true);
		
		virtual bool Render(IPipeline* pPipeline, GP2D_UINT vertexBufferName, GP2D_UINT pVertexArray) override;
		virtual void Release() override;
	};
}