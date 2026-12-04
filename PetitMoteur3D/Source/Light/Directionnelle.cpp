#include "stdafx.h"
#include "Light/Directionnelle.h"

#include "Camera/CameraManager.h"
#include "Utils/Constantes.h"

#include <cmath>

using namespace DirectX;

namespace PM3D
{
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
			halfSize = DIREC_HALF_SIZE + DIREC_MAX_ADD_HALF_SIZE * hauteur/ RADIUS_PLANET;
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

		ExtractFrustumPlanes(matViewProj);
	}
} // namespace PM3D
