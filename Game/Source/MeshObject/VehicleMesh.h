#pragma once
#include "Device/DeviceD3D11.h"
#include "Light/LightId.h"
#include "MeshObject/MeshObject.h"
#include "Resources/Loader.h"

namespace RocketRace
{
	class VehicleMesh : public MeshObject
	{
	private:
		DirectX::XMFLOAT3 posWheelFrontLeft = DirectX::XMFLOAT3();
		DirectX::XMFLOAT3 posWheelFrontRight = DirectX::XMFLOAT3();
		DirectX::XMFLOAT3 posWheelBackLeft = DirectX::XMFLOAT3();
		DirectX::XMFLOAT3 posWheelBackRight = DirectX::XMFLOAT3();

		DirectX::XMMATRIX matTranslationInit = DirectX::XMMatrixTranslation(0.0f, 0.08f, 0.75f);

	public:
		VehicleMesh() = default;

		VehicleMesh(const ILoader& loader, DeviceD3D11* _pDevice);

		void TransferObject(const ILoader& loader);

		void Draw() override;
		void DrawShadowMap(LightId lightId) override;
		
	};
}