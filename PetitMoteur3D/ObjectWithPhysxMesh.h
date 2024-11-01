#pragma once

#include "GameObject.h"

class ObjectWithPhysxMesh : public GameObject
{
public: // A changer

	std::unique_ptr<CObjet3D> mesh;
	PxRigidBody* rigidBody;

	ObjectWithPhysxMesh() { rigidBody = nullptr; mesh = nullptr; };
	ObjectWithPhysxMesh(const ObjectWithPhysxMesh&) = default;
	ObjectWithPhysxMesh& operator=(const ObjectWithPhysxMesh&) = default;
	ObjectWithPhysxMesh(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene, CDispositifD3D11* pDispositif) {

		// Init GameObject
		transform.p = _transform.p;
		transform.q = _transform.q;

		// Init Objet physx
		PxRigidDynamic* pCube = nullptr;
		pCube = pxPhysics->createRigidDynamic(transform);
		PxShape* pCubeShape = pxPhysics->createShape(PxBoxGeometry(PxVec3(size, size, size)), *pxMaterial);
		pCube->attachShape(*pCubeShape);
		pCubeShape->release();
		pxScene->addActor(*pCube);
		rigidBody = pCube;

		// Init mesh
		std::unique_ptr<CBlocEffet1> pBloc = std::make_unique<CBlocEffet1>(size, size, size, pDispositif);
		mesh = std::move(pBloc);
	}
	virtual void Update() {
		auto newTransform = rigidBody->getGlobalPose();
		mesh->Move(newTransform.p.x - transform.p.x, newTransform.p.y - transform.p.y, newTransform.p.z - transform.p.z);
		transform = newTransform;
	};
};