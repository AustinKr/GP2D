#pragma once
/*
Declares basic types
*/

// Fwd decl

typedef struct GLFWwindow GLFWwindow;

// other types
namespace GP2D
{
	typedef short			GP2D_SHORT;
	typedef unsigned short	GP2D_USHORT;
	typedef int				GP2D_INT;
	typedef unsigned int	GP2D_UINT;
	typedef long			GP2D_LONG;
	typedef unsigned long	GP2D_ULONG;

	typedef char			GP2D_BYTE;

	typedef GP2D_UINT GP2D_ENUM;
	typedef GP2D_INT GP2D_SIZEI;

#define GP2D_MOUSE_BUTTON_1 0
#define GP2D_MOUSE_BUTTON_2 1
#define GP2D_MOUSE_BUTTON_3 2
#define GP2D_PRESS 0
#define GP2D_RELEASE 1

}