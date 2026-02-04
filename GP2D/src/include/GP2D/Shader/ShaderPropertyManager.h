#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/Texture.h"
#include "GP2D/Shader/ShaderPropertyTypes.h"
#include <unordered_map>
#include <functional>

namespace GP2D::Shader
{
	// TODO: Test property manager with texture and also force the user to register uniforms or else make it so that uniforms aren't registered
	// Handles buffers with glsl and maybe other types in the future
	// Note: Does NOT store UNIFORMS because it isn't needed
	struct GP2D_API ShaderPropertyManager
	{
	private:
		std::unordered_map<const char*, std::pair<ShaderPropertyTypes, void*>> m_Properties;
		GP2D_UINT m_Program;
	public:
		ShaderPropertyManager();

		void SetProgram(const GP2D_UINT program);

		// Note does not release the texture if it fails
		bool TryRegisterTexture(const char* name, Texture texture);

		// Calls the func and provides the location of the uniform with the given name
		bool TrySetUniform(const char* name, std::function<void(GP2D_INT)> func);

		// Sets the texture and the bit field mask uniforms: [TextureName]_["Red,Green,Blue,Alpha"]Mask
		bool TrySetTexture(const char* name);

		void Release();
	};
}