#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Pipeline/GraphicsTypes.h"
#include "GP2D/Pipeline/Mesh/IMesh.h"
#include <string>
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
		std::string Name;

		inline RenderLayer() : m_NextID{}, Name({}), m_Meshes({}) {}
		inline RenderLayer(std::string name) : m_NextID{}, Name(name), m_Meshes({}) {}

		inline int MeshesCount()
		{
			return m_Meshes.size();
		}

		inline Mesh::IMesh* MeshAt(GP2D_UID identifier)
		{
			if (!m_Meshes.contains(identifier))
				return nullptr;
			return m_Meshes.at(identifier);
		}
		inline std::map<GP2D_UID, Mesh::IMesh*>::iterator begin() { return m_Meshes.begin(); }
		inline std::map<GP2D_UID, Mesh::IMesh*>::iterator end() { return m_Meshes.end(); }

		inline bool RegisterMesh(Mesh::IMesh* pMesh, GP2D_UID id)
		{
			bool succeeded = m_Meshes.insert(std::make_pair(id, pMesh)).second;
			if (succeeded)
				m_NextID = id + 1;
			return succeeded;
		}
		// TODO: This should return the UID
		inline bool RegisterMesh(Mesh::IMesh* pMesh)
		{
			return m_Meshes.insert(std::make_pair(m_NextID++, pMesh)).second;
		}

		inline bool UnregisterMesh(GP2D_UID identifier)
		{
			if (!m_Meshes.contains(identifier))
				return false;

			m_Meshes[identifier]->Release();
			m_Meshes.erase(identifier);
			return true;
		}
		inline bool UnregisterMesh(Mesh::IMesh* pMesh)
		{
			for (auto& iter : m_Meshes)
			{
				if (iter.second != pMesh)
					continue;

				iter.second->Release();
				m_Meshes.erase(iter.first);
				return true;
			}
			return false;
		}
	};
}