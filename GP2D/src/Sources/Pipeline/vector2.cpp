#include "GP2D/Math/vector2.h"

namespace GP2D::Math
{
	GP2D::Math::Float2::operator GP2D::Math::Int2() const
	{
		return Int2((int)X, (int)Y);
	}

	GP2D::Math::Int2::operator GP2D::Math::Float2() const
	{
		return Float2(X, Y);
	}
}