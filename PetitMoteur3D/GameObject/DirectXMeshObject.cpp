#include "stdafx.h"
#include "DirectXMeshObject.h"
#include "../RenderManager.h"

DirectXMeshObject::DirectXMeshObject(std::unique_ptr<Objet3D> _mesh, SWhenRendSimul::Enum whenRendSimul) {
	mesh = std::move(_mesh);

	if (whenRendSimul == SWhenRendSimul::eAlwaysRendSimul) {
		RenderManager::GetInstance().AddMeshAlwaysRendered(this);
	}
	else if (whenRendSimul == SWhenRendSimul::eRendSimulBiomeA) {
		RenderManager::GetInstance().AddMeshCurrentBiome(this);
	}

}