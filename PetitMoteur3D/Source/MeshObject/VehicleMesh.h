#pragma once
#include "Dispositif/DispositifD3D11.h"
#include "Light/TypeLight.h"
#include "MeshObject/ObjetMesh.h"
#include "Ressource/Chargeur.h"

namespace PM3D
{
	class VehicleMesh : public ObjetMesh
	{
	private:
		DirectX::XMFLOAT3 posWheelFrontLeft;
		DirectX::XMFLOAT3 posWheelFrontRight;
		DirectX::XMFLOAT3 posWheelBackLeft;
		DirectX::XMFLOAT3 posWheelBackRight;

		DirectX::XMMATRIX matTranslationInit = DirectX::XMMatrixTranslation(0.0f, 0.08f, 0.75f);

	public:
		VehicleMesh() = default;

		VehicleMesh(const IChargeur& chargeur, DispositifD3D11* _pDispositif);

		void TransfertObjet(const IChargeur& chargeur);

		void Draw() override;
		void DrawShadowMap(STypeLight::Enum typeLight) override;
		
	};
}