#pragma once

#include "MeshObject/Object3D.h"

#include <memory>

namespace RocketRace
{
	class DirectXMeshObject
	{
	protected:
		std::unique_ptr<Object3D> mesh;

	public:
		DirectXMeshObject() noexcept { mesh = nullptr; }
		DirectXMeshObject(std::unique_ptr<Object3D> _mesh) noexcept;

		Object3D* GetMesh() noexcept { return mesh.get(); }
		void SetMesh(std::unique_ptr<Object3D> _mesh) noexcept { mesh = std::move(_mesh); }
	};
} // namespace RocketRace
