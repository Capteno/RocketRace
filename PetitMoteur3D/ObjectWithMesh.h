#pragma once

#include "GameObject.h"

class ObjectWithMesh : public GameObject
{
public:
	std::unique_ptr<CObjet3D> mesh;

	ObjectWithMesh() { mesh = nullptr; }
	ObjectWithMesh(float size, PxTransform _transform, CDispositifD3D11* pDispositif) {

		// Init GameObject
		transform.p = _transform.p;
		transform.q = _transform.q;

		// Init mesh
		std::unique_ptr<CBlocEffet1> pBloc = std::make_unique<CBlocEffet1>(size, size, size, pDispositif);
		mesh = std::move(pBloc);
	}

	virtual void Update() {};
};

