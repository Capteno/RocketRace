#include "stdafx.h"
#include "GameObject/DirectXMeshObject.h"

#include "MeshObject/Objet3D.h"

#include <memory>

namespace PM3D
{
	DirectXMeshObject::DirectXMeshObject(std::unique_ptr<Objet3D> _mesh) noexcept {
		mesh = std::move(_mesh);
	}
} // namespace PM3D
