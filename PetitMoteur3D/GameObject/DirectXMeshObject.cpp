#include "stdafx.h"
#include "DirectXMeshObject.h"
#include "../RenderManager.h"

DirectXMeshObject::DirectXMeshObject(std::unique_ptr<Objet3D> _mesh, bool isInBiomeA) {
	mesh = std::move(_mesh);

	if (isInBiomeA) {
		RenderManager::GetInstance().AddMeshObject(this);
	}
}