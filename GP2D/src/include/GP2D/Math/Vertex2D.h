#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Math/vector2.h"
#include "GP2D/Math/Float3.h"

namespace GP2D::Math
{
	struct GP2D_API Vertex2D
	{
		Math::Float2 pos;
		Math::Float3 uvCoord;
	};
}