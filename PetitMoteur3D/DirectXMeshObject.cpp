#include "stdafx.h"
#include "DirectXMeshObject.h"
#include "RenderManager.h"

DirectXMeshObject::DirectXMeshObject(std::unique_ptr<CObjet3D> _mesh) {

	RenderManager::AddMeshObject(this);

	mesh = std::move(_mesh);
}