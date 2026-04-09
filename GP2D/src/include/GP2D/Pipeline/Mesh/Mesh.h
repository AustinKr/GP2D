#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/Pipeline/Mesh/IMesh.h"

#include "GP2D/Math/Vertex2D.h"
#include "GP2D/Math/vector2.h"

#include "GP2D/Pipeline/Mesh/MeshShaderGroup.h"

#include <vector>
#include <functional>

namespace GP2D::Pipeline::Mesh
{
	// Defines a mesh
	// Coordinates are in world or screen space
	class GP2D_API Mesh : public IMesh
	{
	private:
		void TransformVertexCoordinates(IPipeline* pPipeline, Math::Vertex2D buffer[3]);

	public:

		// This gets added to the vertex positions when rendering
		Math::Float2 Origin;
		// This is multiplied with the vertex positions when rendering
		Math::Float2 Scale;

		// The vertices in the mesh
		std::vector<Math::Vertex2D> Vertices;
		// Every 3 are the indices of each vertex(in Vertices) of a triangle
		std::vector<unsigned int> Triangles;
		// Note: all shaders here are expected to inherit  Shader
		std::vector<MeshShaderGroup> Shaders;

		// If true, transforms vertex coordinates from world space; if false, transforms the vertex coordinate from screen space
		bool UseWorldCoordinates;

		// Extra data that can be passed along to the shader
		void* p_ExtraData;
		// Whether to try to call delete(p_ExtraData)
		bool m_ShouldReleaseData;

		Mesh(bool useWorldCoordinates = true, void* pExtraData = nullptr, bool shouldReleaseData = false);

		virtual bool Render(IPipeline* pPipeline, UINT vertexBufferName, UINT pVertexArray) override;
		virtual void Release() override;
	};
}