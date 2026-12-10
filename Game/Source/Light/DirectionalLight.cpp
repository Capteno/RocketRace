#include "stdafx.h"
#include "Light/DirectionalLight.h"

#include "Camera/CameraManager.h"
#include "Utils/Constants.h"

#include <cmath>

using namespace DirectX;

namespace RocketRace
{
	void DirectionalLight::Init(XMVECTOR dir, XMVECTOR position, XMVECTOR ambient, XMVECTOR diffuse, XMVECTOR specular)
	{
		dirLight = dir;

		lightParams.position = position;
		lightParams.ambient = ambient;
		lightParams.diffuse = diffuse;
		lightParams.specular = specular;

		const XMVECTOR cameraPos = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();
		const XMVECTOR cameraDir = CameraManager::GetInstance().GetCurrentCamera()->GetDirection();

		Update(cameraPos, cameraDir);
	}

	void DirectionalLight::Update(XMVECTOR cameraPos, XMVECTOR cameraDir)
	{
		const float height = XMVectorGetX(XMVector3Length(cameraPos)) - RADIUS_PLANET;
		float halfSize;

		if (height < RADIUS_PLANET || currentHeight < RADIUS_PLANET) {
			currentHeight = height;
			halfSize = DIREC_HALF_SIZE + DIREC_MAX_ADD_HALF_SIZE * height/ RADIUS_PLANET;
			matProj = XMMatrixOrthographicOffCenterLH(-halfSize, halfSize, -halfSize, halfSize, DIREC_NEAR_PLANE, DIREC_FAR_PLANE);
		}
		else {
			halfSize = DIREC_HALF_SIZE + DIREC_MAX_ADD_HALF_SIZE;
		}

		posLight = XMVectorAdd(cameraPos, XMVectorScale(cameraDir, sqrt(2.0f) * halfSize));
		posLight = XMVectorSet(XMVectorGetX(posLight), -1.0f * XMVectorGetY(dirLight) * DIREC_FRUSTUM_HEIGHT, XMVectorGetZ(posLight), 1.0f);

		upLight = XMVectorSet(XMVectorGetX(cameraDir), 0.0f, XMVectorGetZ(cameraDir), 1.0f);
		upLight = XMVector3Transform(upLight, XMMatrixRotationY(XM_PI / 4.0f));

		matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

		matViewProj = matView * matProj;

		frustum.Extract(matViewProj);
	}
} // namespace RocketRace
