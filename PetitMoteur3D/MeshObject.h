#pragma once

#include "GameObject.h"


//==========Dynamic, has no physics, but has render===============
class MeshObject : public GameObject
{
private:
	std::unique_ptr<CObjet3D> mesh;

public:
	MeshObject();
	MeshObject(std::unique_ptr<CObjet3D> _mesh);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }

	virtual void Update() {};
};

