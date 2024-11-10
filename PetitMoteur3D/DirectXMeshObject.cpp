#include "stdafx.h"
#include "DirectXMeshObject.h"
#include "RenderManager.h"

DirectXMeshObject::DirectXMeshObject(std::unique_ptr<Objet3D> _mesh) {
	mesh = std::move(_mesh);
	RenderManager::GetInstance().AddMeshObject(this);
	
}