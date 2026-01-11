#pragma once
#include "GP2D/Framework.h"
#include "GP2D/ShaderType/GL2D_UNIFORM_TYPE.h"
#include "GP2D/Window.h"
#include <unordered_map>
#include <string>

namespace GraphicsPipeline2D::ShaderType
{
	class ShaderProperties
	{
	public:
		typedef std::pair<GLint, GL2D_UNIFORM_TYPE> UNIFORM_PROPERTY;
		// a map that contains the gl location and type of the shader property with the name(key)
		typedef std::unordered_map<const char*, UNIFORM_PROPERTY> UNIFORM_PROPERTIES;

	private:
		UNIFORM_PROPERTIES m_UniformProperties;

	public:
		inline void RegisterProperty(const char* name, UNIFORM_PROPERTY property)
		{
			m_UniformProperties.insert(std::make_pair(name, property));
		}

		// Updates the location of and sets the property
		template<typename TYPE>
		inline bool SetProperty(int program, const char* name, TYPE data)
		{
			if (!m_UniformProperties.contains(name))
				return false;

			UNIFORM_PROPERTY& rProperty = m_UniformProperties[name];

			// Update location
			rProperty.first = glGetUniformLocation(program, name);
			if (rProperty.first == -1)
				Window::TryPrintGlError(std::string("failed to find location of uniform shader variable: ").append(name).append("\n").c_str());

			// Parse and set type
			switch (rProperty.second)
			{
			case GL2D_UNIFORM_INT1:
				glUniform1i(rProperty.first, data);
				break;
			case GL2D_UNIFORM_INT2:
				glUniform2i(rProperty.first, data);
				break;
			case GL2D_UNIFORM_INT3:
				glUniform3i(rProperty.first, data);
				break;
			case GL2D_UNIFORM_INT4:
				glUniform4i(rProperty.first, data);
				break;

			case GL2D_UNIFORM_FLOAT1:
				glUniform1f(rProperty.first, data);
				break;
			case GL2D_UNIFORM_FLOAT2:
				glUniform2f(rProperty.first, data);
				break;
			case GL2D_UNIFORM_FLOAT3:
				glUniform3f(rProperty.first, data);
				break;
			case GL2D_UNIFORM_FLOAT4:
				glUniform4f(rProperty.first, data);
				break;

			case GL2D_UNIFORM_DOUBLE1:
				glUniform1d(rProperty.first, data);
				break;
			case GL2D_UNIFORM_DOUBLE2:
				glUniform2d(rProperty.first, data);
				break;
			case GL2D_UNIFORM_DOUBLE3:
				glUniform3d(rProperty.first, data);
				break;
			case GL2D_UNIFORM_DOUBLE4:
				glUniform4d(rProperty.first, data);
				break;
			}

			return true;
		}
	};
}