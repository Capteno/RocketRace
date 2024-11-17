#pragma once

#include "GameObject.h"
#include "../WhenRendSimul.h"



class DirectXMeshObject
{
protected:
	std::unique_ptr<Objet3D> mesh;


public:
	DirectXMeshObject() { mesh = nullptr; }
	DirectXMeshObject(std::unique_ptr<Objet3D> _mesh, SWhenRendSimul::Enum whenRendSimul);

	Objet3D* GetMesh() { return mesh.get(); }
	void SetMesh(std::unique_ptr<Objet3D> _mesh) { mesh = std::move(_mesh); }

	
	virtual void Anime(float tempsEcoule) {};
};