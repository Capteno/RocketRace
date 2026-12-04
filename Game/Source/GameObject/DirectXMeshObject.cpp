#include "stdafx.h"
#include "GameObject/DirectXMeshObject.h"

#include "MeshObject/Object3D.h"

#include <memory>

namespace RocketRace
{
	DirectXMeshObject::DirectXMeshObject(std::unique_ptr<Object3D> _mesh) noexcept {
		mesh = std::move(_mesh);
	}
} // namespace RocketRace
