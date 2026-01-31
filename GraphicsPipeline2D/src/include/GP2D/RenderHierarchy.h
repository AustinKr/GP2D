#pragma once
#include "GP2D/Framework.h"
#include "GP2D/RenderLayer.h"

#include <vector>

namespace GraphicsPipeline2D
{
	class GRAPHICSPIPELINE2D_API RenderHierarchy
	{
	public:
		typedef std::vector<RenderLayer> LAYERS_CONTAINER;

		RenderHierarchy();
		void Release();

		LAYERS_CONTAINER::iterator GetBegin();
		LAYERS_CONTAINER::iterator GetEnd();

		void InsertLayer(int index, RenderLayer& rLayer);
		void InsertLayer(int index, RenderLayer&& rLayer);
		RenderLayer& GetLayer(int index);
		int GetLayersCount();
	private:
		LAYERS_CONTAINER m_Layers;

	};
}