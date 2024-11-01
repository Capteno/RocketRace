#pragma once

#include "GameObject.h"

class ObjectWithMesh : public GameObject
{
private:
	std::unique_ptr<CObjet3D> mesh;

public:
	ObjectWithMesh();
	ObjectWithMesh(float size, PxTransform _transform, CDispositifD3D11* pDispositif);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }

	virtual void Update() {};
};

