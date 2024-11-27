#include "stdafx.h"
#include "Light.h"
#include "CameraManager.h"

void Light::Init(XMVECTOR dir)
{
	dirLight = dir;

	matProj = XMMatrixOrthographicOffCenterLH(-halfSize, halfSize, -halfSize, halfSize, PLAN_RAPPROCHE, 750.0f);

	Update();
}

void Light::Update()
{
	XMVECTOR cameraPos = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();
	XMVECTOR cameraDir = CameraManager::GetInstance().GetCurrentCamera()->GetDirection();

	posLight = XMVectorAdd(cameraPos, XMVectorScale(cameraDir, sqrt(2) * halfSize));
	posLight = XMVectorSet(XMVectorGetX(posLight), -1.0f * XMVectorGetY(dirLight) * 750.0f, XMVectorGetZ(posLight), 1.0f);

	upLight = XMVectorSet(XMVectorGetX(cameraDir), 0.0f, XMVectorGetZ(cameraDir), 1.0f);
	upLight = XMVector3Transform(upLight, XMMatrixRotationY(XM_PI / 4.0f));

	matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);
	
	matViewProj = matView * matProj;

	ExtractFrustumPlanes(matViewProj);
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