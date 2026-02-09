#pragma once
#include "GP2D/Shader/ShaderPropertyManager.h"
#include "GP2D/Window/Window.h"

#include "glFramework.h"

namespace GP2D::Shader
{
	ShaderPropertyManager::ShaderPropertyManager()
	{
		m_Properties = {};
		m_Program = NULL;
	}

	void ShaderPropertyManager::SetProgram(const GP2D_UINT program)
	{
		m_Program = program;
	}

	bool ShaderPropertyManager::TryRegisterTexture(const char* name, Texture texture)
	{
		// Create texture buffer
		GP2D_UINT textureBufferName;
		glGenTextures(1, &textureBufferName);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, textureBufferName);
		// Set params
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		// Set data
		GP2D_INT internalFormat = GL_RGBA8, format = GL_RGBA, type = GL_UNSIGNED_BYTE;
		switch (texture.BitmapInfoHeader.biBitCount)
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
		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, texture.Size.X, texture.Size.Y, 0, format, type, texture.p_Colors);

		// Compile data
		std::tuple<GP2D_UINT, Texture>* pData = new std::tuple(std::make_tuple(textureBufferName, texture));

		// Try insert
		if (m_Properties.insert(std::make_pair(name, std::make_pair(SHADER_PROPERTY_TEXTURE, pData))).second)
			return true;
		
		// Failed to insert
		glDeleteTextures(1, &textureBufferName);
		delete(pData);
		return false;
	}

	bool ShaderPropertyManager::TrySetUniform(const char* name, std::function<void(GP2D_INT)> func)
	{
		GP2D_INT loc = glGetUniformLocation(m_Program, name);
		if (loc == -1)
			return false;

		func(loc);
		return true;
	}

	bool ShaderPropertyManager::TrySetTexture(const char* name)
	{
		if (!m_Properties.contains(name))
			return false;

		// Get property stored data
		auto pTuple = (std::tuple<GP2D_UINT, Texture>*)m_Properties[name].second;
		GP2D_UINT& rBufferName = std::get<GP2D_UINT>(*pTuple);
		Texture& rTexture = std::get<Texture>(*pTuple);

		if (rTexture.p_Colors = nullptr)
			return false;

		// 32 bits = one full color(4bytes); 8 bits x4 = 256 values x 4 = 0xff x4
		// Set bit masks
		uint32_t maskR = rTexture.BitmapExtraBitMasks.red_mask;
		uint32_t maskG = rTexture.BitmapExtraBitMasks.green_mask;
		uint32_t maskB = rTexture.BitmapExtraBitMasks.blue_mask;
		uint32_t maskA = rTexture.BitmapExtraBitMasks.alpha_mask;

		TrySetUniform(std::string(name).append("_RedMask").c_str(), 
			[&](GP2D_INT loc) { glUniform4f(loc, maskR >> 16 & 0xff, maskR >> 8 & 0xff, maskR & 0xff, maskR >> 24 & 0xff); });

		TrySetUniform(std::string(name).append("_GreenMask").c_str(),
			[&](GP2D_INT loc) { glUniform4f(loc, maskG >> 16 & 0xff, maskG >> 8 & 0xff, maskG & 0xff, maskG >> 24 & 0xff); });

		TrySetUniform(std::string(name).append("_BlueMask").c_str(),
			[&](GP2D_INT loc) { glUniform4f(loc, maskB >> 16 & 0xff, maskB >> 8 & 0xff, maskB & 0xff, maskB >> 24 & 0xff); });

		TrySetUniform(std::string(name).append("_AlphaMask").c_str(),
			[&](GP2D_INT loc) { glUniform4f(loc, maskA >> 16 & 0xff, maskA >> 8 & 0xff, maskA & 0xff, maskA >> 24 & 0xff); });

		TrySetUniform(name, [](GP2D_INT loc) { glUniform1i(loc, 0); }); // Set to texture unit 0
		return true;
	}

	void ShaderPropertyManager::Release()
	{
		for (auto iter : m_Properties)
		{
			switch (iter.second.first)
			{
			case SHADER_PROPERTY_TEXTURE:
			{
				auto pData = (std::tuple<GP2D_UINT, Texture>*)iter.second.second;
				glDeleteTextures(1, &std::get<GP2D_UINT>(*pData));
				std::get<Texture>(*pData).Release();
				delete(pData);
			}
			break;
			}
		}
		m_Properties.clear();
	}

}