#pragma once

#include "Camera/CameraType.h"

#include <DirectXMath.h>

namespace RocketRace
{
	class Camera {
	protected:
		DirectX::XMVECTOR position = DirectX::XMVECTOR();
		DirectX::XMVECTOR direction = DirectX::XMVECTOR();
		DirectX::XMVECTOR up = DirectX::XMVECTOR();

		DirectX::XMMATRIX pMatView = DirectX::XMMATRIX();
		DirectX::XMMATRIX pMatProj = DirectX::XMMATRIX();
		DirectX::XMMATRIX pMatViewProj = DirectX::XMMATRIX();

		ECameraType camType = ECameraType::THIRD_PERSON;

		float fieldOfView = DirectX::XM_PI / 4; 
		float aspectRatio = 1920 / 1080;

	public :
		Camera() = default;

		void Init(	const DirectX::XMVECTOR& position_in,
					const DirectX::XMVECTOR& direction_in,
					const DirectX::XMVECTOR& up_in, 
					float width, float height, 
					ECameraType camType);

		void SetPosition(const DirectX::XMVECTOR& position_in) noexcept	{ position = position_in; };
		void SetDirection(const DirectX::XMVECTOR& direction_in) noexcept { direction = direction_in; }
		void SetUp(const DirectX::XMVECTOR& up_in) noexcept { up = up_in; }
		void Rotate(float deltaTime, float yaw, float pitch) noexcept;

		DirectX::XMVECTOR& GetPosition() noexcept  { return position; }
		DirectX::XMVECTOR& GetDirection() noexcept { return direction; }
		DirectX::XMVECTOR& GetUp() noexcept { return up; }

		DirectX::XMMATRIX& GetMatView() noexcept { return pMatView; }
		DirectX::XMMATRIX& GetMatProj() noexcept { return pMatProj; }
		DirectX::XMMATRIX& GetMatViewProj() noexcept { return pMatViewProj; }

		ECameraType GetType() noexcept { return camType; }

		virtual void Update(bool instant = false);
		void UpdateSize(float width, float height);
	};
} // namespace RocketRace
