#include "GP2D/Pipeline/RenderHierarchy.h"

namespace GP2D::Pipeline
{
	RenderHierarchy::RenderHierarchy() : m_Layers{} {/*nothing*/ }
	void RenderHierarchy::Release()
	{
		// Release all mesh data
		for (auto iter = GetBegin(); iter != GetEnd(); iter++)
		{
			for (auto meshIter = iter->GetBegin(); meshIter != iter->GetEnd(); meshIter++)
			{
				meshIter->second->Release();
			}
		}
		m_Layers.clear();
	}

	RenderHierarchy::LAYERS_CONTAINER::iterator RenderHierarchy::GetBegin()
	{
		return m_Layers.begin();
	}
	RenderHierarchy::LAYERS_CONTAINER::iterator RenderHierarchy::GetEnd()
	{
		return m_Layers.end();
	}

	void RenderHierarchy::InsertLayer(unsigned int index, RenderLayer& rLayer)
	{
		m_Layers.insert(m_Layers.begin() + index, rLayer);
	}
	void RenderHierarchy::InsertLayer(unsigned int index, RenderLayer&& rLayer)
	{
		m_Layers.insert(m_Layers.begin() + index, rLayer);
	}
	RenderLayer& RenderHierarchy::GetLayer(unsigned int index)
	{
		return m_Layers.at(index);
	}
	int RenderHierarchy::FindLayer(const char* name)
	{
		for (int i = 0; i < m_Layers.size(); i++)
		{
			if (m_Layers.at(i).Name == name)
				return i;
		}

		return -1;
	}
	int RenderHierarchy::GetLayersCount()
	{
		return m_Layers.size();
	}
}