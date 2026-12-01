#pragma once

#include "GameObject/DynamicMeshObject.h"

class Penguin : public DynamicMeshObject
{
private:
	bool isGoingToMax = true;

	float posMax = 0.0f;
	float posMin = 0.0f;
	PxVec3 directionDeplacement = { 1.0f, 0.0f, 0.0f };	// X pour le moment -> Aléatoire plus tard ?

	static constexpr float vitesse = 0.01f;
	static constexpr float distanceDeplacement = 0.0f;


	bool isHit = false;

public:
	Penguin() = default;
	Penguin(PxTransform tranform, bool isInBiomeA, bool withHat);
	~Penguin() = default;

	void SetIsHit(bool _bool) noexcept { isHit = _bool; }

	virtual void Update() override;
};