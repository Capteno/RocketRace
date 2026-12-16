#include "stdafx.h"
#include "Camera/Camera.h"

#include "Camera/CameraType.h"
#include "Utils/Constants.h"

using namespace DirectX;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void Camera::Init(	const XMVECTOR& newPosition,
						const XMVECTOR& newDirection,
						const XMVECTOR& newUp,
						float width, float height,
						CameraType type) {
		camType = type;

		position = newPosition;
		direction = XMVector3Normalize(newDirection);
		up = XMVector3Normalize(newUp);

		matView = XMMatrixLookAtLH(newPosition, newDirection, newUp);

		UpdateSize(width, height);
	}

	void Camera::Update(bool /*instant*/) {
		matView = XMMatrixLookAtLH(position, position + direction, up);
		matViewProj = (matView) * (matProj);
	}

	void Camera::UpdateSize(float width, float height) {
		if (!XMScalarNearEqual(height, 0.0f, 0.00001f * 2.0f)) {
			fieldOfView = XM_PI / 4 * height / 1080;

			aspectRatio = width / height;

			if (camType != CameraType::Level) {
				const float farPlane = (camType == CameraType::Free) ? FAR_PLANE_FREE : FAR_PLANE;

				matProj = XMMatrixPerspectiveFovLH(fieldOfView, aspectRatio, NEAR_PLANE, farPlane);
			}
			else {
				const float halfHeight = height / RATIO_HEIGHT;
				matProj = XMMatrixOrthographicOffCenterLH(-halfHeight, halfHeight, -halfHeight, halfHeight, NEAR_PLANE, FAR_PLANE_FREE);
			}
		}
		Update();
	}

	// ==================================================================================================================================================== //
	// =================================================================== ORIENTATION ==================================================================== //
	// ==================================================================================================================================================== //

	void Camera::Rotate(float yaw, float pitch) noexcept {
		// Quaternions de lacet (autour de up) et de tangage (autour de right)
		XMVECTOR qYaw = XMQuaternionRotationAxis(up, yaw);
		XMVECTOR right = XMVector3Cross(up, direction);
		XMVECTOR qPitch = XMQuaternionRotationAxis(right, pitch);

		// Tangage appliqué avant le lacet : équivaut à tourner autour de l'axe latéral déjà tourné par le lacet
		XMVECTOR qCombined = XMQuaternionMultiply(qPitch, qYaw);

		XMVECTOR newDirection = XMVector3Rotate(direction, qCombined);
		newDirection = XMVector3Normalize(newDirection);

		// Projections horizontales : la rotation est refusée si la direction s'inverse
		XMVECTOR projDirection = XMVectorSet(XMVectorGetX(newDirection), 0.0f, XMVectorGetZ(newDirection), 0.0f);
		XMVECTOR prevDirection = XMVectorSet(XMVectorGetX(direction), 0.0f, XMVectorGetZ(direction), 0.0f);

		float dotProduct = XMVectorGetX(XMVector3Dot(projDirection, prevDirection));

		if (dotProduct >= 0.0f) {
			direction = newDirection;
		}
	}
} // namespace RocketRace
