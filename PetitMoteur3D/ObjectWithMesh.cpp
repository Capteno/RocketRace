#include "stdafx.h"
#include "ObjectWithMesh.h"

ObjectWithMesh::ObjectWithMesh() { mesh = nullptr; }

ObjectWithMesh::ObjectWithMesh(float size, PxTransform _transform, CDispositifD3D11* pDispositif) {

	// Init GameObject
	transform.p = _transform.p;
	transform.q = _transform.q;

	// Init mesh
	mesh = std::make_unique<CBlocEffet1>(size, size, size, pDispositif);
}