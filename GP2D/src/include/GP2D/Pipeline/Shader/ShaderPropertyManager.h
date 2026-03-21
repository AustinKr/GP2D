#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include <functional>

namespace GP2D::Pipeline::Shader
{
	// Handles buffers with glsl and maybe other types in the future
	// Note: currently doesn't store any properties- only has helper functions to set them in the shader code
	// Note: Does NOT store UNIFORMS because it isn't needed
	// Note: Textures are stored statically(accessed through GenericPipeline class) for efficiency
	// TODO: In the future, this could store default values for properties
	struct GP2D_API ShaderPropertyManager
	{
	private:
		//std::unordered_map<const char*, std::pair<ShaderPropertyTypes, void*>> m_Properties;
		UINT m_Program;
	public:
		ShaderPropertyManager();

		void SetProgram(const UINT program);

		// Sets the texture and the bit field mask uniforms: [propertyName]_["Red,Green,Blue,Alpha"]Mask
		bool TrySetTexture(const char* textureName, const char* propertyName);

		//void Release();
	};
}