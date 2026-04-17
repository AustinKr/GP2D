#pragma once
#include "GP2D/GraphicsTypes.h"
#include "GP2D/Pipeline/Texture/BitmapTexture.h"
#include <unordered_map>
#include <string>

namespace GP2D::Pipeline::Texture
{
	struct GP2D_API TexturesRegistry
	{
	private:
		// stores a pair with the buffer name and the texture
		std::unordered_map<std::string, std::pair<UINT, BitmapTexture>> m_TexturesRegistry;

		std::string m_DefaultTexture;
	public:

		// Generates a texture buffer and initializes it with the given texture pixels
		bool RegisterTexture(std::string name, BitmapTexture&& rrTexture);
		std::pair<UINT, BitmapTexture>& GetTexture(const char* name);
		bool ContainsTexture(std::string name);

		void Release();
	};
}