#include "stdafx.h"
#include "util.h"

#include "CameraType.h"
#include "Constantes.h"

PxVec3 XMVECTORToPxVec3(XMVECTOR vector)
{
		return PxVec3(vector.vector4_f32[0], vector.vector4_f32[1], vector.vector4_f32[2]);
}

XMVECTOR PxVec3ToXMVECTOR(PxVec3 vector)
{
	return XMVectorSet(vector.x, vector.y, vector.z, 0.0f);
}

PxVec3 PXtoDX(PxVec3 vector)
{
	return PxVec3(-vector.x, vector.y, vector.z);
}

XMVECTOR PXtoDX(XMVECTOR vector)
{
	return XMVectorSet(-vector.vector4_f32[0], vector.vector4_f32[1], vector.vector4_f32[2], vector.vector4_f32[3]);
}

PxTransform GetTransformCamera(PxRigidActor* vehicule, ECameraType camType) {
	const PxVec3 b0 = vehicule->getGlobalPose().q.getBasisVector0();
	const PxVec3 b1 = vehicule->getGlobalPose().q.getBasisVector1();
	const PxVec3 b2 = vehicule->getGlobalPose().q.getBasisVector2();

	PxMat33 mat;
	PxQuat rotationX;
	PxVec3 vecPos;

	if (vehicule != nullptr) {
		switch (camType) {
		case FIRST_PERSON:
			vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_FIRST, Z_DIFF_FIRST));
			mat = PxMat33(b0, b1, b2);
			break;

		case THIRD_PERSON:
			vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(X_DIFF_THIRD, Y_DIFF_THIRD, Z_DIFF_THIRD));
			mat = PxMat33(b0, b1, b2);
			rotationX = PxQuat(ORIENTATION_THIRD, PxVec3(-1.0f, 0.0f, 0.0f));
			mat = mat * PxMat33(rotationX);
			break;

		case BACK:
			vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_BACK, Z_DIFF_BACK));
			mat = PxMat33(-b0, b1, -b2);
			rotationX = PxQuat(ORIENTATION_BACK, PxVec3(-1.0f, 0.0f, 0.0f));
			mat = mat * PxMat33(rotationX);
			break;
		case LEVEL:
		{
			vecPos = vehicule->getGlobalPose().p.getNormalized() * (RADIUS_PLANET + Y_DIFF_LEVEL);
			const PxVec3 dir = -vecPos.getNormalized();
			const PxVec3 b2bis = (b2 - b2.dot(dir) * dir).getNormalized();
			const PxVec3 gauche = b2bis.cross(dir).getNormalized();
			mat = PxMat33(gauche, b2bis, dir);
			break;
		}
		default:
			break;
		}
	}
	return PxTransform(vecPos, PxQuat(mat));
}