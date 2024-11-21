#pragma once

#include "MoteurWindows.h"
#include "VehicleManager.h"

class LightManager
{
private:
	LightManager() = default;
	~LightManager() = default;

	LightManager(const LightManager&) = delete;
	LightManager& operator=(const LightManager&) = delete;
public:
	static LightManager& GetInstance() {
		static LightManager instance;
		return instance;
	}

	XMMATRIX GetMatLightViewProj() {



		PxRigidBody* vehicule = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic();


		float xPovVeh = -vehicule->getGlobalPose().p.x;
		float yPovVeh = vehicule->getGlobalPose().p.y;
		float zPovVeh = vehicule->getGlobalPose().p.z;








		XMVECTOR posLight = XMVectorSet(xPovVeh, yPovVeh+200.0f, zPovVeh, 1.0f);
		XMVECTOR dirLight = XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f);
		XMVECTOR upLight = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);

		XMMATRIX matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);
		float halfHeight = 35.7f;
		float halfWidth = 71.2f;
		XMMATRIX matProj = XMMatrixOrthographicOffCenterLH(-halfWidth, halfWidth, -halfHeight, halfHeight, PLAN_RAPPROCHE, PLAN_ELOIGNE);
		return matView * matProj;
	}


};
