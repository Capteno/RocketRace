#include "stdafx.h"
#include "Headlight.h"
#include "CameraManager.h"
#include "VehicleManager.h"
#include <DirectXMath.h>


using namespace DirectX;

void Headlight::Init(Cote _type)
{
	type = _type;

	lightParams.Ambient = INIT_HEADLIGHT_AMBIENT;
	lightParams.Diffuse = INIT_HEADLIGHT_DIFFUSE;
	lightParams.Specular = INIT_HEADLIGHT_SPECULAR;
	lightParams.isSpot = true;

	matProj = XMMatrixPerspectiveFovLH(HEADLIGHT_FOV, 1.0f, HEADLIGHT_NEAR_PLANE, HEADLIGHT_FAR_PLANE);

	Update();
}

void Headlight::Update()
{
	PxVec3 pos = VehicleManager::GetInstance().GetVehicle()->GetPosition();
	PxQuat rot = VehicleManager::GetInstance().GetVehicle()->GetRotation();

	PxVec3 lateral = rot.getBasisVector0();
	PxVec3 up = rot.getBasisVector1();
	PxVec3 forward = rot.getBasisVector2();

	if (type == Cote::DROITE) { lateral = -lateral; }

	PxVec3 posHL = pos + 0.9f * lateral + 3.7f * forward + 1.2f * up;

	posLight = XMVectorSet(-posHL.x, posHL.y, posHL.z, 1.0f);
	dirLight = XMVectorSet(-forward.x, forward.y, forward.z, 0.0f);
	upLight = XMVectorSet(-up.x, up.y, up.z, 0.0f);

	float angleDeviation = -0.08f;
	if (type == Cote::DROITE) { angleDeviation = -angleDeviation; }

	XMMATRIX rotationMatrix = XMMatrixRotationAxis(upLight, angleDeviation);
	dirLight = XMVector3Transform(dirLight, rotationMatrix);
	dirLight = XMVectorAdd(dirLight, -0.15f * XMVectorSet(-up.x, up.y, up.z, 0.0f));

	lightParams.Position = posLight;
	//dirLight = -dirLight;
	matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

	matViewProj = matView * matProj;

	ExtractFrustumPlanes(matViewProj);
}



