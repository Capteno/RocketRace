#include "stdafx.h"
#include "ProjTunnel.h"
#include "CameraManager.h"
#include "VehicleManager.h"
#include "AudioManager.h"
#include "TextureManager.h"
#include <DirectXMath.h>


using namespace DirectX;

void ProjTunnel::Init(float _angle)
{
	deviationAngle = _angle;

	pMask = TextureManager::GetInstance().GetNewTextureCubeMap(L"Textures/mask.dds")->GetD3DTexture();

	lightParams.isProj = true;
	matProj = XMMatrixPerspectiveFovLH(PROJ_FOV, 1.0f, PROJ_NEAR_PLANE, PROJ_FAR_PLANE);

	posLight = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
	dirLight = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
	upLight = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

	matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

	Update();

	matViewProj = matView * matProj;
	ExtractFrustumPlanes(matViewProj);
}

void ProjTunnel::Update()
{
	const bool isInTunnel = VehicleManager::GetInstance().GetVehicle()->IsInTunnel();

	if (isInTunnel) {

		PxVec3 pos = VehicleManager::GetInstance().GetVehicle()->GetPosition();
		PxQuat rot = VehicleManager::GetInstance().GetVehicle()->GetRotation();
		PxVec3 forward = rot.getBasisVector2();

		pos.x = 0.0;
		pos = pos.getNormalized() * (RADIUS_PLANET + 10.0f);

		XMVECTOR posNorm = XMVector3Normalize(XMVectorSet(-pos.x, pos.y, pos.z, 0.0f));

		XMMATRIX rotationMatrix = XMMatrixRotationY(deviationAngle);
		XMVECTOR deviation = 10.0f * posNorm;
		deviation = XMVector3Transform(deviation, rotationMatrix);

		posLight = XMVectorSet(-pos.x, pos.y, pos.z, 1.0f);
		dirLight = -deviation;
		upLight = posNorm;

		lightParams.Position = posLight;
		lightParams.Diffuse = XMVECTOR{ 1.0f, 0.0f, 0.0f, 0.0f };

		matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

		matViewProj = matView * matProj;

		ExtractFrustumPlanes(matViewProj);
	}
	else {
		lightParams.Diffuse = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	}
}



