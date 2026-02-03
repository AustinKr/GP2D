#pragma once
#include "GP2D/dllClause.h"
#include "Math/float2.h"
#include "Math/float3.h"

namespace GraphicsPipeline2D
{
	struct GRAPHICSPIPELINE2D_API Vertex2D
	{
		Math::float2 pos;
		Math::float3 uvCoord;
	};
}