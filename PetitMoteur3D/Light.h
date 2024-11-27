#pragma once
#include "Constantes.h"
#include <vector>

class Light
{
private:
	XMMATRIX matView;
	XMMATRIX matProj;
	XMMATRIX matViewProj;

	XMVECTOR posLight;
	XMVECTOR dirLight;
	XMVECTOR upLight;

	float halfSize = HALF_SIZE;

	std::vector<XMFLOAT4> planes;

public:
	Light() = default;
	~Light() = default;

	void Init(XMVECTOR dir);
	void Update();

	XMMATRIX GetMatView() const { return matView; }
	XMMATRIX GetMatProj() const { return matProj; }
	XMMATRIX GetMatViewProj() const { return matViewProj; }

	XMVECTOR GetPosLight() const { return posLight; }
	XMVECTOR GetDirLight() const { return dirLight; }
	XMVECTOR GetUpLight() const { return upLight; }

	std::vector<XMFLOAT4> GetPlanes() const { return planes; }

	void ExtractFrustumPlanes(XMMATRIX viewProjMatrix);

};