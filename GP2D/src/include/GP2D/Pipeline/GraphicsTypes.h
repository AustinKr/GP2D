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

	typedef unsigned int GP2D_HEX_COLOR;  // A color (first 8 bits: red; second 8: green; third 8: blue; fourth 16: alpha unused)
	typedef ULONG GP2D_UID;

	typedef UINT GP2D_ENUM;
	typedef INT GP2D_SIZEI;

	enum
	{
		GP2D_NULL_UID = 0,
		GP2D_MOUSE_BUTTON_1 = 0,
		GP2D_MOUSE_BUTTON_2 = 1,
		GP2D_MOUSE_BUTTON_3 = 2,
		GP2D_PRESS = 0,
		GP2D_RELEASE = 1,
	};
}