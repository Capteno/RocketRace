#include "stdafx.h"
#include "SpotTunnel.h"
#include "CameraManager.h"
#include "VehicleManager.h"
#include <DirectXMath.h>


using namespace DirectX;

void SpotTunnel::Init(Tunnel _type, float _angle, int timeInit)
{
	type = _type;
	deviationAngle = _angle;
	time = timeInit;

	posLight = INIT_POS_SPOT;
	dirLight = -XMVector3Normalize(posLight);
	upLight = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

	lightParams.Position = INIT_POS_SPOT;
	lightParams.Ambient = INIT_SPOT_AMBIENT;
	lightParams.Diffuse = GetColor();
	lightParams.Specular = INIT_SPOT_SPECULAR;
	lightParams.isSpot = true;

	matProj = XMMatrixPerspectiveFovLH(SPOT_FOV, 1.0f, SPOT_NEAR_PLANE, SPOT_FAR_PLANE);
	matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

	matViewProj = matView * matProj;

	ExtractFrustumPlanes(matViewProj);
}

void SpotTunnel::Update()
{
	float angle = VehicleManager::GetInstance().GetVehicle()->GetAngle();
	time++;

	if ((angle > 2.90 || angle < -2.97) || (angle > -0.11 && angle < 0.10)) {
		PxVec3 pos = VehicleManager::GetInstance().GetVehicle()->GetPosition();
		PxQuat rot = VehicleManager::GetInstance().GetVehicle()->GetRotation();
		PxVec3 forward = rot.getBasisVector2();

		XMVECTOR posNorm = XMVector3Normalize(XMVectorSet(-pos.x, pos.y, pos.z, 0.0f));

		XMMATRIX rotationMatrix = XMMatrixRotationY(deviationAngle);
		XMVECTOR deviation = 10.0f * posNorm;
		deviation = XMVector3Transform(deviation, rotationMatrix);

		posLight = XMVectorAdd(XMVectorSet(-pos.x, pos.y, pos.z, 1.0f), deviation);
		dirLight = -deviation;
		upLight = XMVectorSet(-forward.x, forward.y, forward.z, 0.0f);

		lightParams.Position = posLight;
		lightParams.Diffuse = GetColor();

		matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

		matViewProj = matView * matProj;

		ExtractFrustumPlanes(matViewProj);
	}
	else {
		lightParams.Diffuse = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	}
}

XMVECTOR SpotTunnel::GetColor()
{
	float speed = 0.01f;
	float intensity = 0.3f;

	// Fréquence de variation
	float omega = speed * 2.0f * XM_PI;

	// RGB basé sur les sinusoïdes déphasées
	float r = intensity * (sin(omega * time) + 1.0f) / 2.0f;              // Rouge
	float g = intensity * (sin(omega * time + 2.0f * XM_PI / 3.0f) + 1.0f) / 2.0f;  // Vert
	float b = intensity * (sin(omega * time + 4.0f * XM_PI / 3.0f) + 1.0f) / 2.0f;  // Bleu

	return XMVectorSet(r, g, b, 1.0f);
}



