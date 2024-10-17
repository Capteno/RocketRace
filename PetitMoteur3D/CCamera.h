#pragma once

#include <DirectXMath.h>

using namespace DirectX;
enum ECameraType {
	FREE,
	LEVEL
};

class CCamera
{
	XMVECTOR position;
	XMVECTOR direction;
	XMVECTOR up;

	XMMATRIX pMatView;
	XMMATRIX pMatProj;
	XMMATRIX pMatViewProj;

public :
	CCamera() = default;
	CCamera(const XMVECTOR& position_in,
			const XMVECTOR& direction_in,
			const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType);

	void CCamera::Init(const XMVECTOR& position_in,
						const XMVECTOR& direction_in,
						const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType);
	void Update();

	void SetPosition(const XMVECTOR& position_in) { position = position_in; };
	void SetDirection(const XMVECTOR& direction_in) { direction = direction_in; }
	void Rotate(float deltaTime, float yaw, float pitch);
	void SetUp(const XMVECTOR& up_in) { up = up_in; }
	XMVECTOR& GetPosition() { return position; }
	XMVECTOR& GetDirection() { return direction; }
	XMVECTOR& GetUp() { return up; }
	XMMATRIX& GetMatView() { return pMatView; }
	XMMATRIX& GetMatProj() { return pMatProj; }
	XMMATRIX& GetMatViewProj() { return pMatViewProj; }
};