#pragma once
#include "MeshObject/ObjetMesh.h"

namespace PM3D
{
	class VehicleMesh : public ObjetMesh
	{
	private:
		XMFLOAT3 posWheelFrontLeft;
		XMFLOAT3 posWheelFrontRight;
		XMFLOAT3 posWheelBackLeft;
		XMFLOAT3 posWheelBackRight;

		XMMATRIX matTranslationInit = XMMatrixTranslation(0.0f, 0.08f, 0.75f);

	public:
		VehicleMesh() = default;

		VehicleMesh(const IChargeur& chargeur, DispositifD3D11* _pDispositif);

		void TransfertObjet(const IChargeur& chargeur);

		void Draw();
		void DrawShadowMap(STypeLight::Enum typeLight);
		
	};
}