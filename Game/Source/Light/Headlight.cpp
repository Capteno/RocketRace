#include "stdafx.h"
#include "Light/Headlight.h"

#include "Core/WindowsEngine.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	void Headlight::Init(Side _type)
	{
		type = _type;

		lightParams.Specular	= HEADLIGHT_SPECULAR;
		lightParams.isSpot		= true;
		lightParams.isReductionAmbient = true;
		lightParams.maxDistanceAmbient = 2.0;

		matProj = XMMatrixPerspectiveFovLH(HEADLIGHT_FOV, 1.0f, HEADLIGHT_NEAR_PLANE, HEADLIGHT_FAR_PLANE);

		Update();
	}

	void Headlight::Update()
	{
		if (WindowsEngine::GetInstance().GetIsNight()) {
			lightParams.Ambient = HEADLIGHT_AMBIENT;
			lightParams.Diffuse = HEADLIGHT_DIFFUSE;
		}
		else {
			lightParams.Ambient = XMVECTOR{ 0.0f, 0.0f, 0.0f, 0.0f };
			lightParams.Diffuse = XMVECTOR{ 0.0f, 0.0f, 0.0f, 0.0f };
		}

		const PxVec3 pos = VehicleManager::GetInstance().GetVehicle()->GetPosition();
		const PxQuat rot = VehicleManager::GetInstance().GetVehicle()->GetRotation();

		const PxVec3 lateral = (type == Side::RIGHT_SIDE) ? -rot.getBasisVector0() : rot.getBasisVector0();
		const PxVec3 up = rot.getBasisVector1();
		const PxVec3 forward = rot.getBasisVector2();

		const PxVec3 posHL = pos + 0.9f * lateral + 3.7f * forward + 1.2f * up;

		posLight	= PxVec3ToXMVECTOR(PXtoDX(posHL));
		dirLight	= PxVec3ToXMVECTOR(PXtoDX(forward));
		upLight		= PxVec3ToXMVECTOR(PXtoDX(up));

		const float angleDeviation = (type == Side::RIGHT_SIDE) ? HEADLIGHT_ANGLE_DEV : -HEADLIGHT_ANGLE_DEV;

		const XMMATRIX rotationMatrix = XMMatrixRotationAxis(upLight, angleDeviation);
		dirLight = XMVector3Transform(dirLight, rotationMatrix);
		dirLight = XMVectorAdd(dirLight, -0.10f * XMVectorSet(-up.x, up.y, up.z, 0.0f));

		lightParams.Position = posLight;
		matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

		matViewProj = matView * matProj;

		ExtractFrustumPlanes(matViewProj);
	}
} // namespace RocketRace
