#include "GP2D/Pipeline/Texture/TexturesRegistry.h"
#include "glFramework.h"

namespace GP2D::Pipeline::Texture
{
	bool TexturesRegistry::RegisterTexture(std::string name, BitmapTexture&& rrTexture)
	{
		// Create texture buffer
		UINT textureBufferName;
		glGenTextures(1, &textureBufferName);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, textureBufferName);
		// Set params
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		// Set data
		INT internalFormat = GL_RGBA8, format = GL_RGBA, type = GL_UNSIGNED_BYTE;
		switch (rrTexture.BitmapInfoHeader.biBitCount)
		{
			/*case 8:
				internalFormat = GL_R;
				format = GL_R;
				break;
			case 16:
				internalFormat = GL_RG;
				format = GL_RG;
				break;*/
		case 24:
			internalFormat = GL_RGB8;
			format = GL_RGB;
			break;
		case 32:
			break;
		default:
			fprintf(stderr, "-error Texture color format not supported!\n");
			return false;
		}
		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, rrTexture.Size.X, rrTexture.Size.Y, 0, format, type, rrTexture.p_Colors);

		// Try insert
		if (!m_TexturesRegistry.insert(std::make_pair(name, std::make_pair(textureBufferName, std::move(rrTexture)))).second)
		{
			// Failed to insert
			glDeleteTextures(1, &textureBufferName);
			rrTexture.Release();
			return false;
		}

		if (m_TexturesRegistry.size() == 1)
			m_DefaultTexture = name;
		
		// succeeded
		return true;
	}

	std::pair<UINT, BitmapTexture>& TexturesRegistry::GetTexture(const char* name)
	{
		if (!ContainsTexture(name))
			return m_TexturesRegistry.at(m_DefaultTexture);
		return m_TexturesRegistry.at(name);
	}

	bool TexturesRegistry::ContainsTexture(std::string name)
	{
		return m_TexturesRegistry.contains(name);
	}

	void TexturesRegistry::Release()
	{
		for (auto& pair : m_TexturesRegistry)
		{
			pair.second.second.Release();
			glDeleteTextures(1, &pair.second.first);
		}
		m_TexturesRegistry.clear();
	}
}