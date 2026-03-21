#pragma once

namespace GP2D::Pipeline::Mesh
{
	// 1st: Head of first triangle;
	// 2nd: End of last triangle; 
	// 3rd: shader
	struct MeshShaderGroup
	{
		unsigned int Head;
		unsigned int End;
		const char* Shader;
	};
}