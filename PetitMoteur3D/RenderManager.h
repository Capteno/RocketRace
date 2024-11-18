#pragma once

#include <vector>
#include "GameObject/DirectXMeshObject.h"

class RenderManager
{
private:
    RenderManager() = default;
    ~RenderManager() = default;

    RenderManager(const RenderManager&) = delete;
    RenderManager& operator=(const RenderManager&) = delete;


public:
    static RenderManager& GetInstance() {
        static RenderManager instance;
        return instance;
    }

	void Cleanup() {
	}
};
