#pragma once
/*
Declares basic types
*/
// TODO: Maybe move GraphicsTypes under GP2D directory and not Pipline

// Fwd decl

typedef struct GLFWwindow GLFWwindow;

// other types
namespace GP2D::Pipeline
{
	typedef short			SHORT;
	typedef unsigned short	USHORT;
	typedef int				INT;
	typedef unsigned int	UINT;
	typedef long			LONG;
	typedef unsigned long	ULONG;
	typedef char			BYTE;

	typedef ULONG GP2D_UID;
	
	typedef UINT GP2D_ENUM;
	typedef INT GP2D_SIZEI;

#define GP2D_NULL_UID 0
#define GP2D_MOUSE_BUTTON_1 0
#define GP2D_MOUSE_BUTTON_2 1
#define GP2D_MOUSE_BUTTON_3 2
#define GP2D_PRESS 0
#define GP2D_RELEASE 1
}