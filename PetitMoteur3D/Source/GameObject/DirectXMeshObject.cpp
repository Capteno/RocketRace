#include "stdafx.h"
#include "GameObject/DirectXMeshObject.h"
#include "Render/RenderManager.h"

DirectXMeshObject::DirectXMeshObject(std::unique_ptr<Objet3D> _mesh) noexcept {
	mesh = std::move(_mesh);
}