#pragma once

#include "GameObject.h"
#include "Terrain.h"

//==========Dynamic, has physics and has render===============
class DynamicMeshObject : public GameObject
{
private:
	std::unique_ptr<CObjet3D> mesh;
	PxRigidDynamic* rigidDynamic;

public:
	DynamicMeshObject();
	DynamicMeshObject(const DynamicMeshObject&) = default;
	DynamicMeshObject& operator=(const DynamicMeshObject&) = default;
	DynamicMeshObject(PhysXData* pxData, std::unique_ptr<CObjet3D> _mesh, PxRigidDynamic* rb, CDispositifD3D11* pDispositif);
	DynamicMeshObject(PhysXData* pxData, std::unique_ptr<CTerrain> _mesh, PxRigidDynamic* rb, CDispositifD3D11* pDispositif);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }
	PxRigidDynamic* GetRigidDynamic() { return rigidDynamic; }
	void SetRigidDynamic(PxRigidDynamic* _rigidDynamic) { rigidDynamic = _rigidDynamic; }

	/*virtual*/ void Update();
};