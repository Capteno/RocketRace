#pragma once

#include "Camera.h"
#include "PhysXData.h"

class VehiculeCamera : public Camera
{
private:
	PxRigidDynamic* vehicule;

	const float yDiff_ThirdBack = 15.0f;
	const float yDiff_Back = 15.0f;

	const float zDiff_First = 15.0f;
	const float zDiff_Third = -150.0f;
	const float zDiff_Back = 150.0f;

	const float orientation_First = 0.0f;
	const float orientation_Third = -0.1f;
	const float orientation_Back = 0.0f;

public:
	VehiculeCamera() = default;																																		 
	VehiculeCamera(const XMVECTOR& position_in, const XMVECTOR& direction_in, const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType) = delete;
	void Init(const XMVECTOR& position_in, const XMVECTOR& direction_in, const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType) = delete; 

	VehiculeCamera(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidDynamic* _vehicule);
	void Init(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidDynamic* _vehicule);

	void Update(ECameraType camType);

	void GetPosDirCamera(PxVec3* pxVecPos, PxVec3* pxVecDir, ECameraType camType);
};