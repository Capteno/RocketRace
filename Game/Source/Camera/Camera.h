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

		DirectX::XMMATRIX matView = DirectX::XMMATRIX();
		DirectX::XMMATRIX matProj = DirectX::XMMATRIX();
		DirectX::XMMATRIX matViewProj = DirectX::XMMATRIX();

		CameraType camType = CameraType::ThirdPerson;

		float fieldOfView = DirectX::XM_PI / 4.0f; 
		float aspectRatio = 1920.0f / 1080.0f;

	public :
		Camera() = default;

		void Init(	const DirectX::XMVECTOR& newPosition,
					const DirectX::XMVECTOR& newDirection,
					const DirectX::XMVECTOR& newUp, 
					float width, float height, 
					CameraType camType);

		void SetPosition(const DirectX::XMVECTOR& newPosition) noexcept	{ position = newPosition; };
		void SetDirection(const DirectX::XMVECTOR& newDirection) noexcept { direction = newDirection; }
		void SetUp(const DirectX::XMVECTOR& newUp) noexcept { up = newUp; }
		void Rotate(float deltaTime, float yaw, float pitch) noexcept;

		DirectX::XMVECTOR& GetPosition() noexcept  { return position; }
		DirectX::XMVECTOR& GetDirection() noexcept { return direction; }
		DirectX::XMVECTOR& GetUp() noexcept { return up; }

		DirectX::XMMATRIX& GetMatView() noexcept { return matView; }
		DirectX::XMMATRIX& GetMatProj() noexcept { return matProj; }
		DirectX::XMMATRIX& GetMatViewProj() noexcept { return matViewProj; }

		CameraType GetType() noexcept { return camType; }

		virtual void Update(bool isInstant = false);
		void UpdateSize(float width, float height);
	};
} // namespace RocketRace
