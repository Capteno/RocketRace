#include "stdafx.h"
#include "DirectXMeshObject.h"
#include "../RenderManager.h"

DirectXMeshObject::DirectXMeshObject(std::unique_ptr<Objet3D> _mesh, SWhenRendSimul::Enum whenRendSimul) {
	mesh = std::move(_mesh);
}