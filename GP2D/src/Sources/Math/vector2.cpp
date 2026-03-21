#include "GP2D/Math/vector2.h"

namespace GP2D::Math
{
	Float2::operator Int2() const
	{
		return Int2((int)X, (int)Y);
	}

	Int2::operator Float2() const
	{
		return Float2(X, Y);
	}

	// TODO: Apparently moving definitions from header to cpp causes a bug in another project
	
	// Float2
	const Float2&& Float2::operator *(const Float2 v) const
	{
		return Float2(X * v.X, Y * v.Y);
	}
	const Float2&& Float2::operator *(const float v) const
	{
		return Float2(X * v, Y * v);
	}
	const Float2&& Float2::operator /(const Float2 v) const
	{
		return Float2(X / v.X, Y / v.Y);
	}
	const Float2&& Float2::operator /(const float v) const
	{
		return Float2(X / v, Y / v);
	}

	const Float2&& Float2::operator -(const Float2 v) const
	{
		return Float2(X - v.X, Y - v.Y);
	}
	const Float2&& Float2::operator +(const Float2 v) const
	{
		return Float2(X + v.X, Y + v.Y);
	}

	const Float2& Float2::operator *=(const Float2& v)
	{
		X *= v.X;
		Y *= v.Y;
		return *this;
	}
	const Float2& Float2::operator /=(const Float2& v)
	{
		X /= v.X;
		Y /= v.Y;
		return *this;
	}
	const Float2& Float2::operator -=(const Float2& v)
	{
		X -= v.X;
		Y -= v.Y;
		return *this;
	}
	const Float2& Float2::operator +=(const Float2& v)
	{
		X += v.X;
		Y += v.Y;
		return *this;
	}

	const Float2& Float2::operator *=(const float& v)
	{
		X *= v;
		Y *= v;
		return *this;
	}
	const Float2& Float2::operator /=(const float& v)
	{
		X /= v;
		Y /= v;
		return *this;
	}


	// Int2
	const Int2&& Int2::operator *(const Int2 v) const
	{
		return Int2(X * v.X, Y * v.Y);
	}
	const Int2&& Int2::operator *(const int v) const
	{
		return Int2(X * v, Y * v);
	}
	const Int2&& Int2::operator /(const Int2 v) const
	{
		return Int2(X / v.X, Y / v.Y);
	}
	const Int2&& Int2::operator /(const int v) const
	{
		return Int2(X / v, Y / v);
	}

	const Int2&& Int2::operator -(const Int2 v) const
	{
		return Int2(X - v.X, Y - v.Y);
	}
	const Int2&& Int2::operator +(const Int2 v) const
	{
		return Int2(X + v.X, Y + v.Y);
	}

	const Int2& Int2::operator *=(const Int2& v)
	{
		X *= v.X;
		Y *= v.Y;
		return *this;
	}
	const Int2& Int2::operator /=(const Int2& v)
	{
		X /= v.X;
		Y /= v.Y;
		return *this;
	}
	const Int2& Int2::operator -=(const Int2& v)
	{
		X -= v.X;
		Y -= v.Y;
		return *this;
	}
	const Int2& Int2::operator +=(const Int2& v)
	{
		X += v.X;
		Y += v.Y;
		return *this;
	}
}