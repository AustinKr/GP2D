#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/IPipeline.h"

namespace GP2D::Mesh
{
	// Should contain the vertex and texture information and handle the drawing of its data
	class GP2D_API IMesh
	{
	public:
		// Whether to draw the mesh
		bool IsActive;
		
		// Return true if no errors
		virtual bool Render(IPipeline* pPipeline, GP2D_UINT vertexBufferName, GP2D_UINT pVertexArray) = 0;
		// Calls delete(this) and releases any buffer or other data
		virtual void Release() = 0;
	};
}