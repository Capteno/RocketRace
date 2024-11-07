#pragma once

#include "GameObject.h"

//==========Static, has physics and render===============
class StaticMeshObjectOld : public GameObject
{
private:
	std::unique_ptr<CObjet3D> mesh;
	PxRigidStatic* rigidStatic;

public:
	StaticMeshObjectOld();
	StaticMeshObjectOld(const StaticMeshObjectOld&) = default;
	StaticMeshObjectOld& operator=(const StaticMeshObjectOld&) = default;
	StaticMeshObjectOld(std::unique_ptr<CObjet3D> _mesh, PxRigidStatic* _rigidStatic);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }
	PxRigidStatic* GetRigidStatic() { return rigidStatic; }
	void SetRigidStatic(PxRigidStatic* _rigidStatic) { rigidStatic = _rigidStatic; }
};