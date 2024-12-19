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