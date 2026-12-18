#include "stdafx.h"
#include "MeshObject/VehicleMesh.h"

#include "Camera/CameraManager.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightId.h"
#include "Light/LightManager.h"
#include "MeshObject/MeshObject.h"
#include "Render/MeshRenderer.h"
#include "Render/Texture/TextureManager.h"
#include "Render/Vertex.h"
#include "Resources/ILoader.h"

#include <d3dx11effect.h>

using namespace DirectX;

namespace RocketRace
{
	DirectX::XMMATRIX VehicleMesh::SubmeshWorld(size_t i) const
	{
		const XMMATRIX world = matTranslationInit * transform.World();

		// Sous-mesh d'une roue : tourné comme la roue PhysX, autour du centre de la roue
		const auto wheelWorld = [&world](VehicleManager::Wheel wheel, const XMFLOAT3& center) {
			return XMMatrixTranslation(-center.x, -center.y, -center.z)
				* VehicleManager::GetInstance().GetWheelRotation(wheel)
				* XMMatrixTranslation(center.x, center.y, center.z)
				* world;
		};

		switch (i) {
		case 0: case 1: case 2:		return wheelWorld(VehicleManager::Wheel::FrontLeft, posWheelFrontLeft);
		case 3: case 4: case 5:		return wheelWorld(VehicleManager::Wheel::BackLeft, posWheelBackLeft);
		case 14: case 15: case 16:	return wheelWorld(VehicleManager::Wheel::FrontRight, posWheelFrontRight);
		case 17: case 18: case 19:	return wheelWorld(VehicleManager::Wheel::BackRight, posWheelBackRight);
		default:					return world;
		}
	}

	VehicleMesh::VehicleMesh(const ILoader& loader) : MeshObject{loader}
	{
		posWheelFrontLeft = loader.GetPosition(2);
		posWheelFrontRight = loader.GetPosition(5312);
		posWheelBackLeft = loader.GetPosition(842);
		posWheelBackRight = loader.GetPosition(6152);
	}

	void VehicleMesh::Draw()
	{
		if (!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox()))
		{
			return;
		}

		for (size_t i = 0; i < mesh->submeshes.size(); ++i)
		{
			MeshRenderer::GetInstance().DrawSubmesh(*mesh, i, SubmeshWorld(i));
		}
	}

	void VehicleMesh::DrawShadowMap(LightId lightId)
	{
		if (!LightManager::GetInstance().IsObjectInFrustum(GetBoundingBox(), lightId) ||
			!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) {
			return;
		}

		for (size_t i = 0; i < mesh->submeshes.size(); ++i)
		{
			MeshRenderer::GetInstance().DrawSubmeshShadow(*mesh, i, SubmeshWorld(i), lightId);
		}
	}
}
