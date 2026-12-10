#pragma once
#include "Light/LightParams.h"

#include <vector>

namespace RocketRace
{
	class Light
	{
	protected:
		DirectX::XMMATRIX matView		= DirectX::XMMATRIX();
		DirectX::XMMATRIX matProj		= DirectX::XMMATRIX();
		DirectX::XMMATRIX matViewProj	= DirectX::XMMATRIX();

		DirectX::XMVECTOR posLight	= DirectX::XMVECTOR();
		DirectX::XMVECTOR dirLight	= DirectX::XMVECTOR();
		DirectX::XMVECTOR upLight	= DirectX::XMVECTOR();

		std::vector<DirectX::XMFLOAT4> planes;

		LightParams lightParams;

		ID3D11ShaderResourceView* mask = nullptr;

		float currentHeight = 0;

	public:
		DirectX::XMMATRIX GetMatView() const noexcept { return matView; }
		DirectX::XMMATRIX GetMatProj() const noexcept { return matProj; }
		DirectX::XMMATRIX GetMatViewProj() const noexcept { return matViewProj; }

		DirectX::XMVECTOR GetPosLight() const noexcept { return posLight; }
		DirectX::XMVECTOR GetDirLight() const noexcept { return dirLight; }
		DirectX::XMVECTOR GetUpLight() const noexcept { return upLight; }

		void SetAmbient(DirectX::XMVECTOR ambient) noexcept { lightParams.ambient = ambient; }
		void SetDiffuse(DirectX::XMVECTOR diffuse) noexcept { lightParams.diffuse = diffuse; }
		void SetSpecular(DirectX::XMVECTOR specular) noexcept { lightParams.specular = specular; }

		LightParams GetLightParams(DirectX::XMMATRIX matWorld) noexcept;

		ID3D11ShaderResourceView* GetMask() const noexcept { return mask; }

		std::vector<DirectX::XMFLOAT4> GetPlanes() const { return planes; }

		void ExtractFrustumPlanes(DirectX::XMMATRIX viewProjMatrix);

	};
} // namespace RocketRace
