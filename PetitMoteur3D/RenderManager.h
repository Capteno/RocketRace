#pragma once

#include <vector>
#include "DirectXMeshObject.h"

class RenderManager
{
private:
	inline static std::vector<DirectXMeshObject*> meshObjects;
public:
	static void RenderScene();
	static void AnimeScene(float tempsEcoule);

	static std::vector<DirectXMeshObject*> GetMeshObjects() { return meshObjects; }
	static void AddMeshObject(DirectXMeshObject* _meshObject);
};