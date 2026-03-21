#pragma once
#include "GP2D/dllClause.h"

namespace GP2D::Math
{
	struct GP2D_API Float2;
	struct GP2D_API Int2;

	struct GP2D_API Float2
	{
		float X;
		float Y;

		operator Int2() const;

		const Float2&& operator *(const Float2 v) const;
		const Float2&& operator *(const float v) const;
		const Float2&& operator /(const Float2 v) const;
		const Float2&& operator /(const float v) const;

		const Float2&& operator -(const Float2 v) const;
		const Float2&& operator +(const Float2 v) const;

		const Float2& operator *=(const Float2& v);
		const Float2& operator /=(const Float2& v);
		const Float2& operator -=(const Float2& v);
		const Float2& operator +=(const Float2& v);

		const Float2& operator *=(const float& v);
		const Float2& operator /=(const float& v);
	};

	struct GP2D_API Int2
	{
		int X;
		int Y;

		operator Float2() const;

		const Int2&& operator *(const Int2 v) const;
		const Int2&& operator *(const int v) const;
		const Int2&& operator /(const Int2 v) const;
		const Int2&& operator /(const int v) const;

		const Int2&& operator -(const Int2 v) const;
		const Int2&& operator +(const Int2 v) const;

		const Int2& operator *=(const Int2& v);
		const Int2& operator /=(const Int2& v);
		const Int2& operator -=(const Int2& v);
		const Int2& operator +=(const Int2& v);
	};


}