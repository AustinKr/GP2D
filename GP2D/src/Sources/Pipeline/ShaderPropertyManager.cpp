#pragma once
#include "GP2D/Pipeline/Shader/ShaderPropertyManager.h"
#include "GP2D/Pipeline/Window/Window.h"
#include "GP2D/Pipeline/GenericPipeline.h"

#include "glFramework.h"

namespace GP2D::Pipeline::Shader
{
	ShaderPropertyManager::ShaderPropertyManager()
	{
		//m_Properties = {};
		m_Program = NULL;
	}

	void ShaderPropertyManager::SetProgram(const UINT program)
	{
		m_Program = program;
	}

	bool ShaderPropertyManager::TrySetTexture(const char* textureName, const char* propertyName)
	{
		// Try get texture
		if (!GenericPipeline::s_Textures.ContainsTexture(textureName))
			return false;
		std::pair<UINT, Texture::BitmapTexture>& rPair = GenericPipeline::s_Textures.GetTexture(textureName);
		if (rPair.second.p_Colors = nullptr)
			return false;

		glBindTexture(GL_TEXTURE_2D, rPair.first);

		// 32 bits = one full color(4bytes); 8 bits x4 = 256 values x 4 = 0xff x4
		// Set bit masks
		uint32_t maskR = rPair.second.BitmapExtraBitMasks.red_mask;
		uint32_t maskG = rPair.second.BitmapExtraBitMasks.green_mask;
		uint32_t maskB = rPair.second.BitmapExtraBitMasks.blue_mask;
		uint32_t maskA = rPair.second.BitmapExtraBitMasks.alpha_mask;
		// TODO: MAke shaders interpret masks as rgba for clarity
		// Set uniforms corresponding to masks
		INT loc = glGetUniformLocation(m_Program, std::string(propertyName).append("_RedMask").c_str());
		glUniform4f(loc, maskR >> 16 & 0xff, maskR >> 8 & 0xff, maskR & 0xff, maskR >> 24 & 0xff);

		loc = glGetUniformLocation(m_Program, std::string(propertyName).append("_GreenMask").c_str());
		glUniform4f(loc, maskG >> 16 & 0xff, maskG >> 8 & 0xff, maskG & 0xff, maskG >> 24 & 0xff);

		loc = glGetUniformLocation(m_Program, std::string(propertyName).append("_BlueMask").c_str());
		glUniform4f(loc, maskB >> 16 & 0xff, maskB >> 8 & 0xff, maskB & 0xff, maskB >> 24 & 0xff);

		loc = glGetUniformLocation(m_Program, std::string(propertyName).append("_AlphaMask").c_str());
		glUniform4f(loc, maskA >> 16 & 0xff, maskA >> 8 & 0xff, maskA & 0xff, maskA >> 24 & 0xff);

		// Set texture uniform to texture unit 0
		loc = glGetUniformLocation(m_Program, propertyName);
		glUniform1i(loc, 0);

		return true;
	}

	/*void ShaderPropertyManager::Release()
	{
		for (auto iter : m_Properties)
		{
			switch (iter.second.first)
			{
			//case SHADER_PROPERTY_TEXTURE: // note: textures were moved to TexturesRegistry struct
			//{
			//	auto pData = (std::tuple<UINT, Texture>*)iter.second.second;
			//	glDeleteTextures(1, &std::get<UINT>(*pData));
			//	std::get<Texture>(*pData).Release();
			//	delete(pData);
			//}
			//break;
			}
		}
		m_Properties.clear();
	}*/

}