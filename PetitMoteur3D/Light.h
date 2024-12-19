#pragma once
#include "Constantes.h"
#include <vector>
#include "LightParams.h"

class Light
{
protected:
	XMMATRIX matView;
	XMMATRIX matProj;
	XMMATRIX matViewProj;

	XMVECTOR posLight;
	XMVECTOR dirLight;
	XMVECTOR upLight;

	std::vector<XMFLOAT4> planes;

	LightParams lightParams;

	ID3D11ShaderResourceView* pMask = nullptr;

	float currentHauteur;

public:
	XMMATRIX GetMatView() const { return matView; }
	XMMATRIX GetMatProj() const { return matProj; }
	XMMATRIX GetMatViewProj() const { return matViewProj; }

	XMVECTOR GetPosLight() const { return posLight; }
	XMVECTOR GetDirLight() const { return dirLight; }
	XMVECTOR GetUpLight() const { return upLight; }

	void SetAmbient(XMVECTOR ambient) { lightParams.Ambient = ambient; }
	void SetDiffuse(XMVECTOR diffuse) { lightParams.Diffuse = diffuse; }
	void SetSpecular(XMVECTOR specular) { lightParams.Specular = specular; }

	LightParams GetLightParams(XMMATRIX matWorld);

	ID3D11ShaderResourceView* GetMask() const { return pMask; }

	std::vector<XMFLOAT4> GetPlanes() const { return planes; }

	void ExtractFrustumPlanes(XMMATRIX viewProjMatrix);

};