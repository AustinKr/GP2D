#pragma once
#include "Math/float2.h"
#include "Math/float3.h"

namespace GraphicsPipeline2D
{
	struct Vertex2D
	{
		Math::float2 pos;
		Math::float3 uvCoord;
	};
}