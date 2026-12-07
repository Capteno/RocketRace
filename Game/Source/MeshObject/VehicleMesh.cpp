#include "stdafx.h"
#include "MeshObject/VehicleMesh.h"

#include "Camera/CameraManager.h"
#include "Core/WindowsEngine.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightManager.h"
#include "Light/LightId.h"
#include "MeshObject/MeshObject.h"
#include "MeshObject/Vertex.h"
#include "Render/Texture/TextureManager.h"
#include "Resources/Loader.h"
#include "Resources/resource.h"

#include <d3dx11effect.h>

using namespace DirectX;

namespace RocketRace
{
	DirectX::XMMATRIX VehicleMesh::SubmeshWorld(size_t i) const
	{
		XMMATRIX frontWheelsRotation = XMMatrixIdentity();
		XMMATRIX matWheelTranslation = XMMatrixIdentity();
		XMMATRIX matTranslationInv = XMMatrixIdentity();

		if (i == 0 || i == 1 || i == 2) {
			frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::FrontLeft);
			matWheelTranslation = XMMatrixTranslation(posWheelFrontLeft.x, posWheelFrontLeft.y, posWheelFrontLeft.z);
			matTranslationInv = XMMatrixTranslation(-posWheelFrontLeft.x, -posWheelFrontLeft.y, -posWheelFrontLeft.z);
		}
		else if (i == 3 || i == 4 || i == 5) {
			frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::BackLeft);
			matWheelTranslation = XMMatrixTranslation(posWheelBackLeft.x, posWheelBackLeft.y, posWheelBackLeft.z);
			matTranslationInv = XMMatrixTranslation(-posWheelBackLeft.x, -posWheelBackLeft.y, -posWheelBackLeft.z);
		}
		else if (i == 14 || i == 15 || i == 16) {
			frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::FrontRight);
			matWheelTranslation = XMMatrixTranslation(posWheelFrontRight.x, posWheelFrontRight.y, posWheelFrontRight.z);
			matTranslationInv = XMMatrixTranslation(-posWheelFrontRight.x, -posWheelFrontRight.y, -posWheelFrontRight.z);
		}
		else if (i == 17 || i == 18 || i == 19) {
			frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::BackRight);
			matWheelTranslation = XMMatrixTranslation(posWheelBackRight.x, posWheelBackRight.y, posWheelBackRight.z);
			matTranslationInv = XMMatrixTranslation(-posWheelBackRight.x, -posWheelBackRight.y, -posWheelBackRight.z);
		}

		return matTranslationInv * frontWheelsRotation * matWheelTranslation * matTranslationInit * transform.World();
	}

	VehicleMesh::VehicleMesh(const ILoader& loader, DeviceD3D11* _pDevice)
	{
		pDevice = _pDevice;
		
		posWheelFrontLeft = loader.GetPosition(2);
		posWheelFrontRight = loader.GetPosition(5312);
		posWheelBackLeft = loader.GetPosition(842);
		posWheelBackRight = loader.GetPosition(6152);
		
		mesh = std::move(Mesh(loader));
		UpdateBoundingBoxWorld();
	}
	
	void VehicleMesh::Draw()
	{
		if (!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) // si l'objet est dans le frustum, on le dessine 
		{
			return;
		}

		for (size_t i = 0; i < mesh.submeshes.size(); ++i)
		{
			MeshRenderer::GetInstance().DrawSubmesh(mesh, i, SubmeshWorld(i));
		}
	}

	void VehicleMesh::DrawShadowMap(LightId lightId)
	{
		if (!LightManager::GetInstance().IsObjectInFrustum(GetBoundingBox(), lightId) ||
			!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) {
			return;
		}

		for (size_t i = 0; i < mesh.submeshes.size(); ++i)
		{
			MeshRenderer::GetInstance().DrawSubmeshShadow(mesh, i, SubmeshWorld(i), lightId);
		}
	}
}