#include "stdafx.h"
#include "CCamera.h"

CCamera::CCamera(const XMVECTOR& position_in,
				 const XMVECTOR& direction_in,
				 const XMVECTOR& up_in)
{
	Init(position_in, direction_in, up_in);
}

void CCamera::Init(const XMVECTOR& position_in,
				const XMVECTOR& direction_in,
				const XMVECTOR& up_in)
{

	// Définir les matrices de vue et de projection
	pMatView = XMMatrixLookAtLH(XMVectorSet(0.0f, 0.0f, -10.0f, 1.0f),
			XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f),
			XMVectorSet(0.0f, 1.0f, 0.0f, 1.0f));
	float champDeVision = XM_PI / 4; // 45 degrés 
	float ratioDAspect = 1.0; // horrible, il faudra corriger ça
	float planRapproche = 2.0;
	float planEloigne = 20.0;
	pMatProj = XMMatrixPerspectiveFovLH(
		champDeVision,
		ratioDAspect,
		planRapproche,
		planEloigne);
	// Calcul de VP à l’avance 
	pMatViewProj = pMatView * pMatProj;

	position = position_in;
	direction = direction_in;
	up = up_in;
}


void CCamera::Update() {
	// Matrice de la vision
	pMatView = XMMatrixLookAtLH(position, (position + direction), up);
	// Recalculer matViewProj
	pMatViewProj = (pMatView) * (pMatProj);
}