#include "stdafx.h"
#include "Camera/Camera.h"

#include "Camera/CameraType.h"
#include "Utils/Constantes.h"

using namespace DirectX;

namespace PM3D
{
	void Camera::Init(	const XMVECTOR& position_in,
						const XMVECTOR& direction_in,
						const XMVECTOR& up_in, 
						float largeur, float hauteur, 
						ECameraType _camType) {

		camType = _camType;

		position = position_in;
		direction = XMVector3Normalize(direction_in);
		up = XMVector3Normalize(up_in);

		// Définir les matrices de vue et de projection
		pMatView = XMMatrixLookAtLH(position_in, direction_in, up_in);

		UpdateSize(largeur, hauteur);
	}

	void Camera::Update(bool /*instant*/) {
		// Matrice de la vision
		pMatView = XMMatrixLookAtLH(position, position + direction, up);
		// Recalculer matViewProj
		pMatViewProj = (pMatView) * (pMatProj);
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
			champDeVision = XM_PI / 4 * height / 1080;

			ratioDAspect = width / height;

			if (camType != LEVEL) {

				const float plan_eloigne = (camType == FREE ) ? PLAN_ELOIGNE_FREE : PLAN_ELOIGNE;

				pMatProj = XMMatrixPerspectiveFovLH(
					champDeVision,
					ratioDAspect,
					PLAN_RAPPROCHE,
					plan_eloigne);
			}
			else {
				const float halfHeight = height / RATIO_HEIGHT;
				pMatProj = XMMatrixOrthographicOffCenterLH(-halfHeight, halfHeight, -halfHeight, halfHeight, PLAN_RAPPROCHE, PLAN_ELOIGNE_FREE);
			}
		}
		Update();
	}
} // namespace PM3D
