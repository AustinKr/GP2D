#pragma once
#include "GP2D/Pipeline/Camera.h"
#include "GP2D/Pipeline/Window/Window.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace GP2D::Pipeline
{
	Camera::Camera() : Origin({ 0,0 }), ScaleFactor(1), m_ScaleRatio({ 1,1 }), m_ScreenSize({ 0,0 }), ScaleFlag(CAMERA_SCALE_HEIGHT)
	{
		/*nothing*/
	}

	Math::Float2 Camera::GetMouseWorld()
	{
		// Get cursor position
		double cursorX, cursorY;
		glfwGetCursorPos(Window::Window::sp_Window, &cursorX, &cursorY);
		cursorY = GetScreenSize().Y - cursorY; // Invert so that now it's from the bottom left of the screen

		// Do conversions
		return ViewportToWorld(
				ScreenToViewport({ int(cursorX), int(cursorY) }));
	}

	// Resizes the camera scale based on the new screen size and camera flags
	void Camera::Resize(int newWidth, int newHeight)
	{
		m_ScreenSize = { newWidth, newHeight };

		switch (ScaleFlag)
		{
		case CAMERA_SCALE_STRETCH:
			m_ScaleRatio = { 1,1 };
			return;
		case CAMERA_SCALE_HEIGHT:
			m_ScaleRatio = { (float)m_ScreenSize.X / (float)m_ScreenSize.Y, 1 }; // Update width to match screen width
			return;
		case CAMERA_SCALE_WIDTH:
			m_ScaleRatio = { 1, (float)m_ScreenSize.Y / (float)m_ScreenSize.X }; // Update height to match screen height
			return;
		}
	}
	Math::Int2 Camera::GetScreenSize()
	{
		return m_ScreenSize;
	}
	// Returns the world size of this camera
	Math::Float2 Camera::GetScale()
	{
		return m_ScaleRatio * ScaleFactor;
	}

	Math::Float2 Camera::ViewportToWorld(Math::Float2 viewport, bool applyOffsets)
	{
		if (applyOffsets)
			viewport -= Math::Float2(.5, .5); // Center
		viewport *= GetScale() * (float)WORLD_UNITS; // Scale
		if (applyOffsets)
			viewport += Origin;			 // Camera origin

		return viewport;
	}
	Math::Float2 Camera::WorldToViewport(Math::Float2 worldPosition, bool applyOffsets)
	{
		if (applyOffsets)
			worldPosition -= Origin;					// Camera origin
		worldPosition /= (GetScale() * (float)WORLD_UNITS); // Scale
		if (applyOffsets)
			worldPosition += Math::Float2(.5, .5);			// Center

		return worldPosition;
	}

	Math::Float2 Camera::ScreenToViewport(Math::Int2 screen) const
	{
		return (Math::Float2)screen / (Math::Float2)m_ScreenSize;
	}
	Math::Float2 Camera::ViewportToScreen(Math::Float2 viewport) const
	{
		return viewport * (Math::Float2)m_ScreenSize;
	}

	Math::Float2 Camera::ViewportToGL(Math::Float2 viewport)
	{
		return viewport * 2.0f - Math::Float2(1, 1);
	}
	Math::Float2 Camera::GLToViewport(Math::Float2 gl)
	{
		return (gl + Math::Float2(1, 1)) / 2.0f;
	}
}