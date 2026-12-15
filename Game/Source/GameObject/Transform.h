#pragma once

#include <DirectXMath.h>

namespace RocketRace
{
	class Transform
	{
	private:
		DirectX::XMMATRIX scaling = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX rotation = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX translation = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX world = DirectX::XMMatrixIdentity();

		// Ordre de composition : échelle, puis rotation, puis translation
		void Update() noexcept { world = scaling * rotation * translation; }

	public:
		// ===== Modification =====
		void SetScaling(DirectX::FXMMATRIX m) noexcept
		{
			scaling = m;
			Update();
		}

		void SetRotation(DirectX::FXMMATRIX m) noexcept
		{
			rotation = m;
			Update();
		}

		void SetTranslation(DirectX::FXMMATRIX m) noexcept
		{
			translation = m;
			Update();
		}

		void SetRotationTranslation(DirectX::FXMMATRIX r, DirectX::CXMMATRIX t) noexcept
		{
			rotation = r;
			translation = t;
			Update();
		}

		// ===== Accesseurs =====
		const DirectX::XMMATRIX& World() const noexcept { return world; }
	};
}
