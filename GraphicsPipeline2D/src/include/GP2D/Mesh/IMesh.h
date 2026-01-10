#pragma once
#include "GP2D/Framework.h"
#include "GP2D/IPipeline.h"

namespace GraphicsPipeline2D::Mesh
{
	// Should contain the vertex and texture information and handle the drawing of its data
	class IMesh
	{
	public:
		virtual void Render(IPipeline* pPipeline, GLuint vertexBufferName, GLuint pVertexArray) = 0;
		// Calls delete(this) and releases any buffer or other data
		virtual void Release() = 0;
	};
}