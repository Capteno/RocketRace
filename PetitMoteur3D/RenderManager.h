#pragma once

#include <vector>

class DirectXMeshObject;

class RenderManager
{
private:
	static std::vector<DirectXMeshObject*> meshObjects;
public:
	static void RenderScene();
	static void AnimeScene();

	static std::vector<DirectXMeshObject*> GetMeshObjects() { return meshObjects; }
	static void AddMeshObject(DirectXMeshObject* _meshObject);
};