#include "stdafx.h"
#include "Camera/Camera.h"

#include "Camera/CameraType.h"
#include "Utils/Constants.h"

using namespace DirectX;

namespace RocketRace
{
	void Camera::Init(	const XMVECTOR& newPosition,
						const XMVECTOR& newDirection,
						const XMVECTOR& newUp, 
						float width, float height, 
						CameraType type) {

		camType = type;

		position = newPosition;
		direction = XMVector3Normalize(newDirection);
		up = XMVector3Normalize(newUp);

		// Définir les matrices de vue et de projection
		matView = XMMatrixLookAtLH(newPosition, newDirection, newUp);

		UpdateSize(width, height);
	}

	void Camera::Update(bool /*instant*/) {
		// Matrice de la vision
		matView = XMMatrixLookAtLH(position, position + direction, up);
		// Recalculer matViewProj
		matViewProj = (matView) * (matProj);
	}

	void Camera::Rotate(float deltaTime, float yaw, float pitch) noexcept {
		// Create rotation quaternions for yaw and pitch
		XMVECTOR qYaw = XMQuaternionRotationAxis(up, yaw * deltaTime); // Yaw around up
		XMVECTOR right = XMVector3Cross(up, direction); // Get the right vector
		XMVECTOR qPitch = XMQuaternionRotationAxis(right, pitch * deltaTime); // Pitch around right

		// Combine the rotations
		XMVECTOR qCombined = XMQuaternionMultiply(qYaw, qPitch);

		XMVECTOR newDirection = XMVector3Rotate(direction, qCombined);
		newDirection = XMVector3Normalize(newDirection);

		XMVECTOR projDirection = XMVectorSet(XMVectorGetX(newDirection), 0.0f, XMVectorGetZ(newDirection), 0.0f);
		XMVECTOR prevDirection = XMVectorSet(XMVectorGetX(direction), 0.0f, XMVectorGetZ(direction), 0.0f);

		float dotProduct = XMVectorGetX(XMVector3Dot(projDirection, prevDirection));

		if (dotProduct >= 0.0f)
			direction = newDirection;
	}

	void Camera::UpdateSize(float width, float height) {
		if (!XMScalarNearEqual(height, 0.0f, 0.00001f * 2.0f)) {
			fieldOfView = XM_PI / 4 * height / 1080;

			aspectRatio = width / height;

			if (camType != CameraType::Level) {

				const float farPlane = (camType == CameraType::Free ) ? FAR_PLANE_FREE : FAR_PLANE;

				matProj = XMMatrixPerspectiveFovLH(
					fieldOfView,
					aspectRatio,
					NEAR_PLANE,
					farPlane);
			}
			else {
				const float halfHeight = height / RATIO_HEIGHT;
				matProj = XMMatrixOrthographicOffCenterLH(-halfHeight, halfHeight, -halfHeight, halfHeight, NEAR_PLANE, FAR_PLANE_FREE);
			}
		}
		Update();
	}
} // namespace RocketRace
