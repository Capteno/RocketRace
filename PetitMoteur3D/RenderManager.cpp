#include "stdafx.h"
#include "RenderManager.h"

void RenderManager::AddMeshObject(DirectXMeshObject* _meshObject) { 
	if (_meshObject != nullptr)
		meshObjects.push_back(_meshObject); 
}
