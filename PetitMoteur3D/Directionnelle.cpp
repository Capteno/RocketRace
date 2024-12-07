#include "stdafx.h"
#include "Directionnelle.h"
#include "CameraManager.h"
#include "VehicleManager.h"

void Directionnelle::Init(XMVECTOR dir, XMVECTOR position, XMVECTOR ambient, XMVECTOR diffuse, XMVECTOR specular)
{
	dirLight = dir;

	lightParams.Position = position;
	lightParams.Ambient = ambient;
	lightParams.Diffuse = diffuse;
	lightParams.Specular = specular;

	XMVECTOR cameraPos = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();
	XMVECTOR cameraDir = CameraManager::GetInstance().GetCurrentCamera()->GetDirection();

	Update(cameraPos, cameraDir);
}

void Directionnelle::Update(XMVECTOR cameraPos, XMVECTOR cameraDir)
{
	const float hauteur = XMVectorGetX(XMVector3Length(cameraPos)) - RADIUS_PLANET;
	float halfSize;

	if (hauteur < RADIUS_PLANET || currentHauteur < RADIUS_PLANET) {
		currentHauteur = hauteur;
		halfSize = LIGHT_HALF_SIZE + LIGHT_MAX_ADD_HALF_SIZE * hauteur/ RADIUS_PLANET;
		matProj = XMMatrixOrthographicOffCenterLH(-halfSize, halfSize, -halfSize, halfSize, LIGHT_NEAR_PLANE, LIGHT_FAR_PLANE);
	}
	else {
		halfSize = LIGHT_HALF_SIZE + LIGHT_MAX_ADD_HALF_SIZE;
	}

	posLight = XMVectorAdd(cameraPos, XMVectorScale(cameraDir, sqrt(2) * halfSize));
	posLight = XMVectorSet(XMVectorGetX(posLight), -1.0f * XMVectorGetY(dirLight) * LIGHT_FRUSTUM_HEIGHT, XMVectorGetZ(posLight), 1.0f);

	upLight = XMVectorSet(XMVectorGetX(cameraDir), 0.0f, XMVectorGetZ(cameraDir), 1.0f);
	upLight = XMVector3Transform(upLight, XMMatrixRotationY(XM_PI / 4.0f));

	matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);
	
	matViewProj = matView * matProj;

	ExtractFrustumPlanes(matViewProj);
}