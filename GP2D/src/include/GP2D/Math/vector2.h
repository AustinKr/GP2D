#pragma once
#include "GP2D/dllClause.h"

namespace GP2D::Math
{
	// TODO: Could move other operators in vector2.h to .cpp

	struct GP2D_API Float2;
	struct GP2D_API Int2;

	struct GP2D_API Float2
	{
		float X;
		float Y;

		operator Int2() const;

		inline const Float2&& operator *(const Float2 v) const
		{
			return Float2(X * v.X, Y * v.Y);
		}
		inline const Float2&& operator *(const float v) const
		{
			return Float2(X * v, Y * v);
		}
		inline const Float2&& operator /(const Float2 v) const
		{
			return Float2(X / v.X, Y / v.Y);
		}
		inline const Float2&& operator /(const float v) const
		{
			return Float2(X / v, Y / v);
		}

		inline const Float2&& operator -(const Float2 v) const
		{
			return Float2(X - v.X, Y - v.Y);
		}
		inline const Float2&& operator +(const Float2 v) const
		{
			return Float2(X + v.X, Y + v.Y);
		}

		inline const Float2& operator *=(const Float2& v)
		{
			X *= v.X;
			Y *= v.Y;
			return *this;
		}
		inline const Float2& operator /=(const Float2& v)
		{
			X /= v.X;
			Y /= v.Y;
			return *this;
		}
		inline const Float2& operator -=(const Float2& v)
		{
			X -= v.X;
			Y -= v.Y;
			return *this;
		}
		inline const Float2& operator +=(const Float2& v)
		{
			X += v.X;
			Y += v.Y;
			return *this;
		}

		inline const Float2& operator *=(const float& v)
		{
			X *= v;
			Y *= v;
			return *this;
		}
		inline const Float2& operator /=(const float& v)
		{
			X /= v;
			Y /= v;
			return *this;
		}
	};

	struct GP2D_API Int2
	{
		int X;
		int Y;

		operator Float2() const;

		inline const Int2&& operator *(const Int2 v) const
		{
			return Int2(X * v.X, Y * v.Y);
		}
		inline const Int2&& operator *(const int v) const
		{
			return Int2(X * v, Y * v);
		}
		inline const Int2&& operator /(const Int2 v) const
		{
			return Int2(X / v.X, Y / v.Y);
		}
		inline const Int2&& operator /(const int v) const
		{
			return Int2(X / v, Y / v);
		}

		inline const Int2&& operator -(const Int2 v) const
		{
			return Int2(X - v.X, Y - v.Y);
		}
		inline const Int2&& operator +(const Int2 v) const
		{
			return Int2(X + v.X, Y + v.Y);
		}

		inline const Int2& operator *=(const Int2& v)
		{
			X *= v.X;
			Y *= v.Y;
			return *this;
		}
		inline const Int2& operator /=(const Int2& v)
		{
			X /= v.X;
			Y /= v.Y;
			return *this;
		}
		inline const Int2& operator -=(const Int2& v)
		{
			X -= v.X;
			Y -= v.Y;
			return *this;
		}
		inline const Int2& operator +=(const Int2& v)
		{
			X += v.X;
			Y += v.Y;
			return *this;
		}
	};


}