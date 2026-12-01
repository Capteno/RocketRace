#pragma once

#include "Utils/Constantes.h"
#include "Camera/CameraType.h"

#include <DirectXMath.h>

using namespace DirectX;

class Camera {
protected:
	XMVECTOR position = XMVECTOR();
	XMVECTOR direction = XMVECTOR();
	XMVECTOR up = XMVECTOR();

	XMMATRIX pMatView = XMMATRIX();
	XMMATRIX pMatProj = XMMATRIX();
	XMMATRIX pMatViewProj = XMMATRIX();

	ECameraType camType = ECameraType::THIRD_PERSON;

	float champDeVision = XM_PI / 4; 
	float ratioDAspect = 1920 / 1080;

public :
	Camera() = default;

	void Init(	const XMVECTOR& position_in,
				const XMVECTOR& direction_in,
				const XMVECTOR& up_in, 
				float largeur, float hauteur, 
				ECameraType camType);

	void SetPosition(const XMVECTOR& position_in) noexcept	{ position = position_in; };
	void SetDirection(const XMVECTOR& direction_in) noexcept { direction = direction_in; }
	void SetUp(const XMVECTOR& up_in) noexcept { up = up_in; }
	void Rotate(float deltaTime, float yaw, float pitch) noexcept;

	XMVECTOR& GetPosition() noexcept  { return position; }
	XMVECTOR& GetDirection() noexcept { return direction; }
	XMVECTOR& GetUp() noexcept { return up; }

	XMMATRIX& GetMatView() noexcept { return pMatView; }
	XMMATRIX& GetMatProj() noexcept { return pMatProj; }
	XMMATRIX& GetMatViewProj() noexcept { return pMatViewProj; }

	ECameraType GetType() noexcept { return camType; }

	virtual void Update(bool instant = false);
	void UpdateSize(float width, float height);
};