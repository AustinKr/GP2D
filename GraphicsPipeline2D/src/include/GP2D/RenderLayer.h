#pragma once
#include "GP2D/Mesh/IMesh.h"
#include <string>
#include <map>

namespace GraphicsPipeline2D
{
	// TODO: Should probably try to make meshes and shaders not initialized on the heap
	// A container for mesh data
	class RenderLayer
	{
	public: typedef int UID;

	private:
		// Contains the addresses of each mesh
		std::map<UID, Mesh::IMesh*> m_Meshes;
		UID m_NextID;
	public:
		std::string Name;

		inline RenderLayer() : m_NextID{}, Name({}), m_Meshes({}) {}
		inline RenderLayer(std::string name) : m_NextID{}, Name(name), m_Meshes({}) {}

		inline int MeshesCount()
		{
			return m_Meshes.size();
		}

		inline Mesh::IMesh* MeshAt(UID identifier)
		{
			if (!m_Meshes.contains(identifier))
				return nullptr;
			return m_Meshes.at(identifier);
		}
		inline std::map<UID, Mesh::IMesh*>::iterator begin() { return m_Meshes.begin(); }
		inline std::map<UID, Mesh::IMesh*>::iterator end() { return m_Meshes.end(); }

		inline bool RegisterMesh(Mesh::IMesh* pMesh, UID id)
		{
			bool succeeded = m_Meshes.insert(std::make_pair(id, pMesh)).second;
			if (succeeded)
				m_NextID = id + 1;
			return succeeded;
		}
		inline bool RegisterMesh(Mesh::IMesh* pMesh)
		{
			return m_Meshes.insert(std::make_pair(m_NextID++, pMesh)).second;
		}

		inline bool UnregisterMesh(UID identifier)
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