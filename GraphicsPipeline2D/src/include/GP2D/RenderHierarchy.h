#pragma once
#include "GP2D/Framework.h"
#include "GP2D/RenderLayer.h"

#include <vector>

namespace GraphicsPipeline2D
{
	class RenderHierarchy
	{
	public:
		typedef std::vector<RenderLayer> LAYERS_CONTAINER;

		GRAPHICSPIPELINE2D_API RenderHierarchy();
		GRAPHICSPIPELINE2D_API void Release();

		GRAPHICSPIPELINE2D_API LAYERS_CONTAINER::iterator GetBegin();
		GRAPHICSPIPELINE2D_API LAYERS_CONTAINER::iterator GetEnd();

		GRAPHICSPIPELINE2D_API void InsertLayer(int index, RenderLayer& rLayer);
		GRAPHICSPIPELINE2D_API void InsertLayer(int index, RenderLayer&& rLayer);
		GRAPHICSPIPELINE2D_API RenderLayer& GetLayer(int index);
		GRAPHICSPIPELINE2D_API int GetLayersCount();
	private:
		LAYERS_CONTAINER m_Layers;

	};
}