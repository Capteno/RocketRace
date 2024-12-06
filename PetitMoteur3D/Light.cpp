#include "stdafx.h"
#include "Light.h"
#include "CameraManager.h"

void Light::Init(XMVECTOR dir, XMVECTOR position, XMVECTOR ambient, XMVECTOR diffuse, XMVECTOR specular)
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

void Light::InitSpot()
{
	dirLight = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
	upLight = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
	posLight = INIT_POS_SPOT;

	lightParams.Position = INIT_POS_SPOT;
	lightParams.Ambient = INIT_SPOT_AMBIENT;
	lightParams.Diffuse = INIT_SPOT_DIFFUSE;
	lightParams.Specular = INIT_SPOT_SPECULAR;
	lightParams.isSpot = true;

	matProj = XMMatrixPerspectiveFovLH(XM_PI / 2.0f, 1.0f, SPOT_NEAR_PLANE, SPOT_FAR_PLANE);
	matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

	matViewProj = matView * matProj;

	ExtractFrustumPlanes(matViewProj);
}

void Light::Update(XMVECTOR cameraPos, XMVECTOR cameraDir)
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

LightParams Light::GetLightParams(XMMATRIX matWorld) {
	lightParams.matWorldViewProj = XMMatrixTranspose(matWorld * matViewProj);
	return lightParams;
}

void Light::ExtractFrustumPlanes(XMMATRIX viewProjMatrix) {
	planes = std::vector<XMFLOAT4>();

	// Left Frustum Plane
	// Add first column of the matrix to the fourth column
	planes.push_back(XMFLOAT4(viewProjMatrix._14 + viewProjMatrix._11,
		viewProjMatrix._24 + viewProjMatrix._21,
		viewProjMatrix._34 + viewProjMatrix._31,
		viewProjMatrix._44 + viewProjMatrix._41));

	// Right Frustum Plane
	// Subtract first column of matrix from the fourth column
	planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._11,
		viewProjMatrix._24 - viewProjMatrix._21,
		viewProjMatrix._34 - viewProjMatrix._31,
		viewProjMatrix._44 - viewProjMatrix._41));

	// Top Frustum Plane
	// Subtract second column of matrix from the fourth column
	planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._12,
		viewProjMatrix._24 - viewProjMatrix._22,
		viewProjMatrix._34 - viewProjMatrix._32,
		viewProjMatrix._44 - viewProjMatrix._42));


	// Bottom Frustum Plane
	// Add second column of the matrix to the fourth column
	planes.push_back(XMFLOAT4(viewProjMatrix._14 + viewProjMatrix._12,
		viewProjMatrix._24 + viewProjMatrix._22,
		viewProjMatrix._34 + viewProjMatrix._32,
		viewProjMatrix._44 + viewProjMatrix._42));

	// Near Frustum Plane
	// We could add the third column to the fourth column to get the near plane,
	// but we don't have to do this because the third column IS the near plane
	planes.push_back(XMFLOAT4(viewProjMatrix._13,
		viewProjMatrix._23,
		viewProjMatrix._33,
		viewProjMatrix._43));

	// Far Frustum Plane
	// Subtract third column of matrix from the fourth column
	planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._13,
		viewProjMatrix._24 - viewProjMatrix._23,
		viewProjMatrix._34 - viewProjMatrix._33,
		viewProjMatrix._44 - viewProjMatrix._43));
}