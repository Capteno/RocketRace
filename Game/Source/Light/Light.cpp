#include "stdafx.h"
#include "Light/Light.h"

#include "Light/LightParams.h"

using namespace DirectX;

namespace RocketRace
{
	LightParams Light::GetLightParams(XMMATRIX matWorld) noexcept {
		lightParams.matWorldViewProj = XMMatrixTranspose(matWorld * matViewProj);
		return lightParams;
	}
} // namespace RocketRace
