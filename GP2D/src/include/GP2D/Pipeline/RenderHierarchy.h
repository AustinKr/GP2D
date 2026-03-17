#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Pipeline/RenderLayer.h"

#include <vector>

namespace GP2D::Pipeline
{
	class GP2D_API RenderHierarchy
	{
	public:
		typedef std::vector<RenderLayer> LAYERS_CONTAINER; // TODO: Maybe create an ordered map with names as keys

		RenderHierarchy();
		void Release();

		LAYERS_CONTAINER::iterator GetBegin();
		LAYERS_CONTAINER::iterator GetEnd();

		void InsertLayer(unsigned int index, RenderLayer& rLayer);
		void InsertLayer(unsigned int index, RenderLayer&& rLayer);
		RenderLayer& GetLayer(unsigned int index);
		int GetLayersCount();
	private:
		LAYERS_CONTAINER m_Layers;

	};
}