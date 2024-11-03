#include "stdafx.h"
#include "MeshObject.h"

MeshObject::MeshObject() { mesh = nullptr; }

MeshObject::MeshObject(std::unique_ptr<CObjet3D> _mesh) {

	// Init mesh
	mesh = std::move(_mesh);
}