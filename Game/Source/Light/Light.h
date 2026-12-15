#pragma once
#include "Light/LightParams.h"
#include "Render/Frustum.h"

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

		Frustum frustum;

		LightParams lightParams;

		ID3D11ShaderResourceView* mask = nullptr;

		float currentHeight = 0;

		// view, view×proj et frustum à partir de posLight, dirLight et upLight
		void UpdateView() noexcept
		{
			matView = DirectX::XMMatrixLookAtLH(posLight, DirectX::XMVectorAdd(posLight, dirLight), upLight);
			matViewProj = matView * matProj;
			frustum.Extract(matViewProj);
		}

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

		const Frustum& GetFrustum() const noexcept { return frustum; }
	};
} // namespace RocketRace
