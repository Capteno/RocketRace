#pragma once
#include "Constantes.h"
#include <vector>
#include "LightParams.h"

class Light
{
private:
	XMMATRIX matView;
	XMMATRIX matProj;
	XMMATRIX matViewProj;

	XMVECTOR posLight;
	XMVECTOR dirLight;
	XMVECTOR upLight;

	std::vector<XMFLOAT4> planes;

	LightParams lightParams;

	float currentHauteur;

public:
	Light() = default;
	~Light() = default;

	void Init(XMVECTOR dir, XMVECTOR position, XMVECTOR ambient, XMVECTOR diffuse, XMVECTOR specular);
	void InitSpot();
	void Update(XMVECTOR cameraPos, XMVECTOR cameraDir);

	XMMATRIX GetMatView() const { return matView; }
	XMMATRIX GetMatProj() const { return matProj; }
	XMMATRIX GetMatViewProj() const { return matViewProj; }

	XMVECTOR GetPosLight() const { return posLight; }
	XMVECTOR GetDirLight() const { return dirLight; }
	XMVECTOR GetUpLight() const { return upLight; }

	LightParams GetLightParams(XMMATRIX matWorld);

	std::vector<XMFLOAT4> GetPlanes() const { return planes; }

	void ExtractFrustumPlanes(XMMATRIX viewProjMatrix);

};