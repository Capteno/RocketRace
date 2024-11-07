#pragma once

#include "GameObject.h"
#include "Terrain.h"

//==========Dynamic, has physics and has render===============
class DynamicMeshObjectOld : public GameObject
{
private:
	std::unique_ptr<CObjet3D> mesh;
	PxRigidDynamic* rigidDynamic;

public:
	DynamicMeshObjectOld();
	DynamicMeshObjectOld(const DynamicMeshObjectOld&) = default;
	DynamicMeshObjectOld& operator=(const DynamicMeshObjectOld&) = default;
	DynamicMeshObjectOld(std::unique_ptr<CObjet3D> _mesh, PxRigidDynamic* rigidDynamic);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }
	PxRigidDynamic* GetRigidDynamic() { return rigidDynamic; }
	void SetRigidDynamic(PxRigidDynamic* _rigidDynamic) { rigidDynamic = _rigidDynamic; }

	/*virtual*/ void Update();
};