#pragma once

#include <DirectXMath.h>

namespace RocketRace
{
	class Transform
	{
	public:
		void SetScaling(DirectX::FXMMATRIX m) noexcept { scaling = m;     Update(); }
		void SetRotation(DirectX::FXMMATRIX m) noexcept { rotation = m;    Update(); }
		void SetTranslation(DirectX::FXMMATRIX m) noexcept { translation = m; Update(); }
		void SetRotationTranslation(DirectX::FXMMATRIX r, DirectX::CXMMATRIX t) noexcept {
			rotation = r;
			translation = t; 
			Update();
		}

		const DirectX::XMMATRIX& World() const noexcept { return world; }

	private:
		void Update() noexcept { world = scaling * rotation * translation; }   // ordre actuel, ne pas changer

		DirectX::XMMATRIX scaling = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX rotation = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX translation = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX world = DirectX::XMMatrixIdentity();
	};
}