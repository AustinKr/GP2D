#pragma once
#include "GP2D/GraphicsTypes.h"
#include "GP2D/Pipeline/Texture/Texture.h"
#include <unordered_map>

namespace GP2D::Pipeline::Texture
{
	// TODO: Could make a directory for Texture.h and this.h
	struct GP2D_API TexturesRegistry
	{
	private:
		// stores a pair with the buffer name and the texture
		std::unordered_map<const char*, std::pair<UINT, Texture>> m_TexturesRegistry;

	public:
		// Generates a texture buffer and initializes it with the given texture pixels
		bool RegisterTexture(const char* name, Texture&& rrTexture);
		std::pair<UINT, Texture>& GetTexture(const char* name);
		bool ContainsTexture(const char* name);

		void Release();
	};
}