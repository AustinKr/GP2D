#pragma once
#ifdef GP2D_EXPORTS
#define GP2D_API __declspec(dllexport)
#else
#define GP2D_API __declspec(dllimport)
#endif