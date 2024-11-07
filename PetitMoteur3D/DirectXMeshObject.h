#pragma once

#include "GameObject.h"

class DirectXMeshObject
{
protected:
	std::unique_ptr<CObjet3D> mesh;

public:
	DirectXMeshObject() { mesh = nullptr; }
	DirectXMeshObject(std::unique_ptr<CObjet3D> _mesh);

	CObjet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<CObjet3D> _mesh) { mesh = std::move(_mesh); }

	virtual void Update() {};
	virtual void Anime(float tempsEcoule) {};
};