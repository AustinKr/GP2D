#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Pipeline/GraphicsTypes.h"
#include "GP2D/Pipeline/Texture.h"
#include "GP2D/Pipeline/Shader/ShaderPropertyTypes.h"
#include <unordered_map>
#include <functional>

namespace GP2D::Pipeline::Shader
{
	// Handles buffers with glsl and maybe other types in the future
	// Note: currently doesn't store any properties- only has helper functions to set them in the shader code
	// Note: Does NOT store UNIFORMS because it isn't needed
	// Note: Textures are stored statically(accessed through GenericPipeline class) for efficiency
	struct GP2D_API ShaderPropertyManager
	{
	private:
		//std::unordered_map<const char*, std::pair<ShaderPropertyTypes, void*>> m_Properties;
		UINT m_Program;
	public:
		ShaderPropertyManager();

		void SetProgram(const UINT program);

		// TODO: Maybe just make this method safely get and return the location or remove entirely
		// Calls the func and provides the location of the uniform with the given name
		bool TrySetUniform(const char* name, std::function<void(INT)> func);

		// Sets the texture and the bit field mask uniforms: [propertyName]_["Red,Green,Blue,Alpha"]Mask
		bool TrySetTexture(const char* textureName, const char* propertyName);

		//void Release();
	};
}