#pragma once
#include "GameObject/DirectXMeshObject.h"
#include "AfficheurSprite.h"
using namespace PM3D;
class LoadingScreen : public DirectXMeshObject
{
	int width;
	int height;
	~LoadingScreen() = default;
public:
	static LoadingScreen& GetInstance() {
		static LoadingScreen instance;
		return instance;
	}
	void SetMesh(std::unique_ptr<AfficheurSprite> _mesh) {
		mesh = std::move(_mesh);
	}
	void Init();
	void Quit();
	void Draw();
};

