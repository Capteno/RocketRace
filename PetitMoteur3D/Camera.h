#pragma once

#include <DirectXMath.h>

using namespace DirectX;
enum ECameraType {
	FREE,
	LEVEL,
	FIRST_PERSON,
	THIRD_PERSON,
	BACK
};

class Camera
{
protected:
	XMVECTOR position;
	XMVECTOR direction;
	XMVECTOR up;

	XMMATRIX pMatView;
	XMMATRIX pMatProj;
	XMMATRIX pMatViewProj;

	float champDeVision = XM_PI / 4; // 45 degrés 
	float ratioDAspect = 1920 / 1080;
	const float planRapproche = 0.1;
	const float planEloigne = 10000.0; // A changer
	const float SPEED = 0.25f; 
	const float DIRECTION_Y_MAX = 1.0f;
	const float DIRECTION_Y_MIN = -1.0f;
	const float SENSIBILITY_X = 0.0001f;
	const float SENSIBILITY_Y = 0.0001f;

public :
	Camera() = default;
	Camera(const XMVECTOR& position_in,
			const XMVECTOR& direction_in,
			const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType);

	void Init(const XMVECTOR& position_in,
			const XMVECTOR& direction_in,
			const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType);

	void SetPosition(const XMVECTOR& position_in) { position = position_in; };
	void SetDirection(const XMVECTOR& direction_in) { direction = direction_in; }
	void SetUp(const XMVECTOR& up_in) { up = up_in; }
	void Rotate(float deltaTime, float yaw, float pitch);
	XMVECTOR& GetPosition() { return position; }
	XMVECTOR& GetDirection() { return direction; }
	XMVECTOR& GetUp() { return up; }
	XMMATRIX& GetMatView() { return pMatView; }
	XMMATRIX& GetMatProj() { return pMatProj; }
	XMMATRIX& GetMatViewProj() { return pMatViewProj; }
	float GetSpeed() { return SPEED; }
	float GetDirectionMax_Y() { return DIRECTION_Y_MAX ; }
	float GetDirectionMin_Y() { return DIRECTION_Y_MIN ; }
	float GetSensibility_X() { return SENSIBILITY_X; }
	float GetSensibility_Y() { return SENSIBILITY_Y; }

	virtual void Update();
	void ChangeSize(float width, float height, ECameraType camType);
};