#include "stdafx.h"
#include "MeshObject/Object3D.h"

#include "Core/WindowsEngine.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <limits>
#include <memory>

using namespace DirectX;

namespace RocketRace
{
	Object3D::Object3D() noexcept { pDevice = WindowsEngine::GetInstance().GetDevice(); }

	void Object3D::InitEffect()
	{
		pConstantBuffer = DXCreate::CreateConstantBuffer<ShadersParams>(pDevice->GetD3DDevice());

		pEffect = ShaderManager::GetInstance().GetShader<Vertex>("MiniPhongSMPCF").GetEffect();
		pVertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("MiniPhongSMPCF").GetInputLayout();
		pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);

		pEffectSM = ShaderManager::GetInstance().GetShader<Vertex>("ShadowMap").GetEffect();
		pVertexLayoutSM = ShaderManager::GetInstance().GetShader<Vertex>("ShadowMap").GetInputLayout();
		pTechniqueSM = pEffectSM->GetTechniqueByIndex(0);
		pPassSM = pTechniqueSM->GetPassByIndex(0);
		pPassSMSpot = pTechniqueSM->GetPassByIndex(1);
		pPassSMProj = pTechniqueSM->GetPassByIndex(2);
	}

	void Object3D::UpdateBoundingBoxWorld() {
		constexpr float big = std::numeric_limits<float>::max();
		constexpr float low = std::numeric_limits<float>::lowest();

		AABBWorld = {big, low, big, low, big, low};

		const BoundingBox bb = mesh.AABB;

		float x[2] = { bb.xMin, bb.xMax };
		float y[2] = { bb.yMin, bb.yMax };
		float z[2] = { bb.zMin, bb.zMax };

		for (auto xx : x) {
			for (auto yy : y) {
				for (auto zz : z) {
					XMMATRIX posMat;
					posMat._11 = xx;
					posMat._12 = yy;
					posMat._13 = zz;
					posMat._14 = 1;

					posMat = XMMatrixMultiply(posMat, matWorld);

					AABBWorld.xMin = std::min(AABBWorld.xMin, posMat._11);
					AABBWorld.yMin = std::min(AABBWorld.yMin, posMat._12);
					AABBWorld.zMin = std::min(AABBWorld.zMin, posMat._13);

					AABBWorld.xMax = std::max(AABBWorld.xMax, posMat._11);
					AABBWorld.yMax = std::max(AABBWorld.yMax, posMat._12);
					AABBWorld.zMax = std::max(AABBWorld.zMax, posMat._13);

				}
			}
		}
	}
}