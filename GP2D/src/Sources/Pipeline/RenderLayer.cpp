#pragma once
#include "GP2D/Pipeline/RenderLayer.h"

namespace GP2D::Pipeline
{
	RenderLayer::RenderLayer() : m_NextID{}, Name(""), m_Meshes({}) {}
	RenderLayer::RenderLayer(const char* name) : m_NextID{}, Name(name), m_Meshes({}) {}

	int RenderLayer::MeshesCount()
	{
		return m_Meshes.size();
	}

	Mesh::IMesh* RenderLayer::MeshAt(GP2D_UID identifier)
	{
		if (!m_Meshes.contains(identifier))
			return nullptr;
		return m_Meshes.at(identifier);
	}
	std::map<GP2D_UID, Mesh::IMesh*>::iterator RenderLayer::GetBegin() { return m_Meshes.begin(); }
	std::map<GP2D_UID, Mesh::IMesh*>::iterator RenderLayer::GetEnd() { return m_Meshes.end(); }

	bool RenderLayer::RegisterMesh(Mesh::IMesh* pMesh, GP2D_UID id)
	{
		bool succeeded = m_Meshes.insert(std::make_pair(id, pMesh)).second;
		if (succeeded)
			m_NextID = id + 1;
		return succeeded;
	}

	GP2D_UID RenderLayer::RegisterMesh(Mesh::IMesh* pMesh)
	{
		if (!m_Meshes.insert(std::make_pair(m_NextID, pMesh)).second)
			return GP2D_NULL_UID;

		return m_NextID++;
	}

	bool RenderLayer::UnregisterMesh(GP2D_UID identifier)
	{
		if (!m_Meshes.contains(identifier))
			return false;

		m_Meshes[identifier]->Release();
		m_Meshes.erase(identifier);
		return true;
	}
	bool RenderLayer::UnregisterMesh(Mesh::IMesh* pMesh)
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
}