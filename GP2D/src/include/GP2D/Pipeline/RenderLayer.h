#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/GraphicsTypes.h"
#include "GP2D/Pipeline/Mesh/IMesh.h"
#include <map>

namespace GP2D::Pipeline
{
	// A container for mesh data
	class GP2D_API RenderLayer
	{
	private:
		// Contains the addresses of each mesh
		std::map<GP2D_UID, Mesh::IMesh*> m_Meshes;
		GP2D_UID m_NextID;
	public:
		const char* Name;

		RenderLayer();
		RenderLayer(const char* name);

		int MeshesCount();

		Mesh::IMesh* MeshAt(GP2D_UID identifier);
		std::map<GP2D_UID, Mesh::IMesh*>::iterator GetBegin();
		std::map<GP2D_UID, Mesh::IMesh*>::iterator GetEnd();

		bool RegisterMesh(Mesh::IMesh* pMesh, GP2D_UID id);

		GP2D_UID RegisterMesh(Mesh::IMesh* pMesh);

		bool UnregisterMesh(GP2D_UID identifier);
		bool UnregisterMesh(Mesh::IMesh* pMesh);
	};
}