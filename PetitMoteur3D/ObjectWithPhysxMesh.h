#pragma once

#include "GameObject.h"

class ObjectWithPhysxMesh : public GameObject
{
private:
	std::unique_ptr<CObjet3D> mesh;
	PxRigidBody* rigidBody;

public:
	ObjectWithPhysxMesh();
	ObjectWithPhysxMesh(const ObjectWithPhysxMesh&) = default;
	ObjectWithPhysxMesh& operator=(const ObjectWithPhysxMesh&) = default;
	ObjectWithPhysxMesh(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene, CDispositifD3D11* pDispositif);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }
	PxRigidBody* GetRigidBody() { return rigidBody; }
	void SetRigidBody(PxRigidBody* _rigidBody) { rigidBody = _rigidBody; }

	virtual void Update();
};