#pragma once
#include "Utils/Constantes.h"
#include <vector>
#include "Light/LightParams.h"

class Light
{
protected:
	XMMATRIX matView		= XMMATRIX();
	XMMATRIX matProj		= XMMATRIX();
	XMMATRIX matViewProj	= XMMATRIX();

	XMVECTOR posLight	= XMVECTOR();
	XMVECTOR dirLight	= XMVECTOR();
	XMVECTOR upLight	= XMVECTOR();

	std::vector<XMFLOAT4> planes;

	LightParams lightParams;

	ID3D11ShaderResourceView* pMask = nullptr;

	float currentHauteur = 0;

public:
	XMMATRIX GetMatView() const noexcept { return matView; }
	XMMATRIX GetMatProj() const noexcept { return matProj; }
	XMMATRIX GetMatViewProj() const noexcept { return matViewProj; }

	XMVECTOR GetPosLight() const noexcept { return posLight; }
	XMVECTOR GetDirLight() const noexcept { return dirLight; }
	XMVECTOR GetUpLight() const noexcept { return upLight; }

	void SetAmbient(XMVECTOR ambient) noexcept { lightParams.Ambient = ambient; }
	void SetDiffuse(XMVECTOR diffuse) noexcept { lightParams.Diffuse = diffuse; }
	void SetSpecular(XMVECTOR specular) noexcept { lightParams.Specular = specular; }

	LightParams GetLightParams(XMMATRIX matWorld) noexcept;

	ID3D11ShaderResourceView* GetMask() const noexcept { return pMask; }

	std::vector<XMFLOAT4> GetPlanes() const { return planes; }

	void ExtractFrustumPlanes(XMMATRIX viewProjMatrix);

};