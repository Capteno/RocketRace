#pragma once

#include "Camera/CameraType.h"

#include <DirectXMath.h>

namespace RocketRace
{
	class Camera {
	protected:
		// Repère de la caméra
		DirectX::XMVECTOR position = DirectX::XMVECTOR();
		DirectX::XMVECTOR direction = DirectX::XMVECTOR();
		DirectX::XMVECTOR up = DirectX::XMVECTOR();

		// Matrices
		DirectX::XMMATRIX matView = DirectX::XMMATRIX();
		DirectX::XMMATRIX matProj = DirectX::XMMATRIX();
		DirectX::XMMATRIX matViewProj = DirectX::XMMATRIX();

		CameraType camType = CameraType::ThirdPerson;

		// Projection
		float aspectRatio = 1920.0f / 1080.0f;
		float screenHeight = 1080.0f;	// hauteur de fenêtre pour laquelle l'angle de vue vaut FIELD_OF_VIEW

	public:
		// ===== Cycle de vie =====
		Camera() = default;

		void Init(	const DirectX::XMVECTOR& newPosition,
					const DirectX::XMVECTOR& newDirection,
					const DirectX::XMVECTOR& newUp,
					float width, float height, float newScreenHeight,
					CameraType camType);

		virtual void Update(bool isInstant = false);
		void UpdateSize(float width, float height);

		// ===== Orientation =====
		void SetPosition(const DirectX::XMVECTOR& newPosition) noexcept { position = newPosition; }
		void SetDirection(const DirectX::XMVECTOR& newDirection) noexcept { direction = newDirection; }
		void SetUp(const DirectX::XMVECTOR& newUp) noexcept { up = newUp; }
		void Rotate(float yaw, float pitch) noexcept;	// angles en radians

		// ===== Accesseurs =====
		DirectX::XMVECTOR& GetPosition() noexcept { return position; }
		DirectX::XMVECTOR& GetDirection() noexcept { return direction; }
		DirectX::XMVECTOR& GetUp() noexcept { return up; }

		DirectX::XMMATRIX& GetMatView() noexcept { return matView; }
		DirectX::XMMATRIX& GetMatProj() noexcept { return matProj; }
		DirectX::XMMATRIX& GetMatViewProj() noexcept { return matViewProj; }

		CameraType GetType() noexcept { return camType; }
	};
} // namespace RocketRace
