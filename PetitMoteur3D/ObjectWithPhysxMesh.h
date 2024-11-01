#pragma once

#include "GameObject.h"
#include "Terrain.h"

class ObjectWithPhysxMesh : public GameObject
{
private:
	std::unique_ptr<CObjet3D> mesh;
	PxRigidBody* rigidBody;

public:
	ObjectWithPhysxMesh();
	ObjectWithPhysxMesh(const ObjectWithPhysxMesh&) = default;
	ObjectWithPhysxMesh& operator=(const ObjectWithPhysxMesh&) = default;
	ObjectWithPhysxMesh(PhysXData* pxData, std::unique_ptr<CObjet3D> _mesh, PxRigidBody* rb, CDispositifD3D11* pDispositif);
	ObjectWithPhysxMesh(PhysXData* pxData, std::unique_ptr<CTerrain> _mesh, PxRigidBody* rb, CDispositifD3D11* pDispositif);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }
	PxRigidBody* GetRigidBody() { return rigidBody; }
	void SetRigidBody(PxRigidBody* _rigidBody) { rigidBody = _rigidBody; }

	/*virtual*/ void Update();
};