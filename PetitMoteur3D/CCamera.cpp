#include "stdafx.h"
#include "CCamera.h"

CCamera::CCamera(const XMVECTOR& position_in,
				 const XMVECTOR& direction_in,
				 const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType)
{
	Init(position_in, direction_in, up_in, largeur, hauteur, camType);
}

void CCamera::Init(const XMVECTOR& position_in,
				const XMVECTOR& direction_in,
				const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType)
{

	position = position_in;
	direction = XMVector3Normalize(direction_in);
	up = XMVector3Normalize(up_in);

	// Définir les matrices de vue et de projection
	pMatView = XMMatrixLookAtLH(position_in, direction_in, up_in);

	ChangeSize(largeur, hauteur, camType);

}


void CCamera::Update() {
	// Matrice de la vision
	pMatView = XMMatrixLookAtLH(position, position + direction, up);
	// Recalculer matViewProj
	pMatViewProj = (pMatView) * (pMatProj);
}

void CCamera::Rotate(float deltaTime, float yaw, float pitch) {
	// Create rotation quaternions for yaw and pitch
	XMVECTOR qYaw = XMQuaternionRotationAxis(up, yaw * deltaTime); // Yaw around up
	XMVECTOR right = XMVector3Cross(up, direction); // Get the right vector
	XMVECTOR qPitch = XMQuaternionRotationAxis(right, pitch * deltaTime); // Pitch around right

	// Combine the rotations
	XMVECTOR qCombined = XMQuaternionMultiply(qYaw, qPitch);

	// Apply rotation to the direction vector
	direction = XMVector3Rotate(direction, qCombined);
	direction = XMVector3Normalize(direction); // Normalize to maintain direction integrity

}

void CCamera::ChangeSize(float width, float height, ECameraType camType) {
	if (!XMScalarNearEqual(height, 0.0f, 0.00001f * 2.0f)) {
		champDeVision = XM_PI / 4 * height / 1080;

		ratioDAspect = width / height;

		if (camType == FREE) {
			pMatProj = XMMatrixPerspectiveFovLH(
				champDeVision,
				ratioDAspect,
				planRapproche,
				planEloigne);
		}
		else if (camType == LEVEL) {
			float halfWidth = width / 150.0f;
			float halfHeight = height / 150.0f;
			pMatProj = XMMatrixOrthographicOffCenterLH(-halfWidth, halfWidth, -halfHeight, halfHeight, planRapproche, planEloigne);
		}


		// Calcul de VP à l’avance 
		pMatViewProj = pMatView * pMatProj;

	}

	Update();
}