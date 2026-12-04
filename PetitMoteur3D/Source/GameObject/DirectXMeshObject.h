#pragma once

#include "MeshObject/Objet3D.h"

#include <memory>

namespace PM3D
{
	class DirectXMeshObject
	{
	protected:
		std::unique_ptr<Objet3D> mesh;

	public:
		DirectXMeshObject() noexcept { mesh = nullptr; }
		DirectXMeshObject(std::unique_ptr<Objet3D> _mesh) noexcept;

		Objet3D* GetMesh() noexcept { return mesh.get(); }
		void SetMesh(std::unique_ptr<Objet3D> _mesh) noexcept { mesh = std::move(_mesh); }
	};
} // namespace PM3D
