#pragma once
#include "GP2D/Framework.h"
#include "GP2D/IPipeline.h"

namespace GraphicsPipeline2D::Mesh
{
	// Should contain the vertex and texture information and handle the drawing of its data
	class GRAPHICSPIPELINE2D_API IMesh
	{
	public:
		// Whether to draw the mesh
		bool IsActive;
		
		// Return true if no errors
		virtual bool Render(IPipeline* pPipeline, GLuint vertexBufferName, GLuint pVertexArray) = 0;
		// Calls delete(this) and releases any buffer or other data
		virtual void Release() = 0;
	};
}