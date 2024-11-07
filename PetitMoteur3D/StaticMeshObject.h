#pragma once

#include "DirectXMeshObject.h"
#include "PhysXStaticObject.h"

class StaticMeshObject : public DirectXMeshObject, public PhysXStaticObject
{
public:
	StaticMeshObject();
	StaticMeshObject(const StaticMeshObject&) = default;
	StaticMeshObject& operator=(const StaticMeshObject&) = default;
	StaticMeshObject(std::unique_ptr<CObjet3D> _mesh, PxRigidStatic* _rigidStatic);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }

	PxRigidStatic* GetRigidStatic() { return rigidStatic; }
	void SetRigidStatic(PxRigidStatic* _rigidStatic) { rigidStatic = _rigidStatic; }
};

