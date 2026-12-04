#include "stdafx.h"
#include "Light/ProjTunnel.h"

#include "GameObject/Vehicle/VehicleManager.h"
#include "UI/UIManager.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	void ProjTunnel::Init(float _angle)
	{
		deviationAngle = _angle;

		lightParams.isProj = true;
		matProj = XMMatrixPerspectiveFovLH(PROJ_FOV, 2.0f, PROJ_NEAR_PLANE, PROJ_FAR_PLANE);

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
			pMask = UIManager::GetInstance().GetTextureTimeHalfTurn();

			PxVec3 pos = VehicleManager::GetInstance().GetVehicle()->GetPosition();
			PxQuat rot = VehicleManager::GetInstance().GetVehicle()->GetRotation();

			pos.x = 0.0;
			pos = pos.getNormalized() * (RADIUS_PLANET + 5.0f);

			XMVECTOR posNorm = XMVector3Normalize(PxVec3ToXMVECTOR(PXtoDX(pos)));

			XMMATRIX rotationMatrix = XMMatrixRotationY(deviationAngle);
			XMVECTOR deviation = 10.0f * posNorm;
			deviation = XMVector3Transform(deviation, rotationMatrix);

			XMVECTOR tunnel = XMVector3Cross(XMVector3Normalize(-deviation), posNorm);
			if (deviationAngle < 0.0f) {
				tunnel = -tunnel;
			}
			XMVECTOR forward = PxVec3ToXMVECTOR(PXtoDX(rot.getBasisVector2()));
			XMVECTOR deviationTunnel = XMVector3Dot(forward, tunnel) * tunnel;

			posLight = PxVec3ToXMVECTOR(PXtoDX(pos));
			posLight = posLight + 15 * deviationTunnel;
			dirLight = -deviation;
			upLight = posNorm;



			lightParams.Position = posLight;
			lightParams.Diffuse = XMVECTOR{ 1.0f, 1.0f, 1.0f, 0.0f };

			matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

			matViewProj = matView * matProj;

			ExtractFrustumPlanes(matViewProj);
		}
		else {
			lightParams.Diffuse = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
		}
	}
} // namespace RocketRace
