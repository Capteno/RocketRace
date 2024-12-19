#pragma once

#include "Constantes.h"
#include "CameraType.h"

#include <DirectXMath.h>

using namespace DirectX;

class Camera {
protected:
	XMVECTOR position;
	XMVECTOR direction;
	XMVECTOR up;

	XMMATRIX pMatView;
	XMMATRIX pMatProj;
	XMMATRIX pMatViewProj;

	ECameraType camType;

	float champDeVision = XM_PI / 4; 
	float ratioDAspect = 1920 / 1080;

public :
	Camera() = default;

	void Init(	const XMVECTOR& position_in,
				const XMVECTOR& direction_in,
				const XMVECTOR& up_in, 
				float largeur, float hauteur, 
				ECameraType camType);

	void SetPosition(const XMVECTOR& position_in)	{ position = position_in; };
	void SetDirection(const XMVECTOR& direction_in) { direction = direction_in; }
	void SetUp(const XMVECTOR& up_in) { up = up_in; }
	void Rotate(float deltaTime, float yaw, float pitch);

	XMVECTOR& GetPosition()  { return position; }
	XMVECTOR& GetDirection() { return direction; }
	XMVECTOR& GetUp() { return up; }

	XMMATRIX& GetMatView() { return pMatView; }
	XMMATRIX& GetMatProj() { return pMatProj; }
	XMMATRIX& GetMatViewProj() { return pMatViewProj; }

	ECameraType GetType() { return camType; }

	virtual void Update(bool instant = false);
	void UpdateSize(float width, float height);
};