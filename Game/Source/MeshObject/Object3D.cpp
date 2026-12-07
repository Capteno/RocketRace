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

	void Object3D::InitBoundingBox(size_t nbrVertices) {

		nbVertices = nbrVertices;
		BoundingBox boundingBox = {
			-std::numeric_limits<float>::lowest(),	// xMin
			std::numeric_limits<float>::lowest(), 	// xMax
			-std::numeric_limits<float>::lowest(),	// yMin
			std::numeric_limits<float>::lowest(),	// yMax
			-std::numeric_limits<float>::lowest(),	// zMin
			std::numeric_limits<float>::lowest(),	// zMax
		};
		
		for (size_t i = 0; i < nbrVertices; ++i) {	// creer AABB de l'objet avec les coordonnées maximales et minimales de ses sommets
			const DirectX::XMFLOAT3& pos = vertices[i].GetPosition();

			if (boundingBox.xMin > pos.x)			boundingBox.xMin = pos.x;
			else if (boundingBox.xMax < pos.x)		boundingBox.xMax = pos.x;

			if (boundingBox.yMin > pos.y)			boundingBox.yMin = pos.y;
			else if (boundingBox.yMax < pos.y)		boundingBox.yMax = pos.y;

			if (boundingBox.zMin > pos.z)			boundingBox.zMin = pos.z;
			else if (boundingBox.zMax < pos.z)		boundingBox.zMax = pos.z;
		}

		SetBoundingBox(std::make_unique<BoundingBox>(boundingBox));
	}

	void Object3D::UpdateBoundingBoxWorld() {

		BoundingBox boundingBox = {
			-std::numeric_limits<float>::lowest(),	// xMin
			std::numeric_limits<float>::lowest(), 	// xMax
			-std::numeric_limits<float>::lowest(),	// yMin
			std::numeric_limits<float>::lowest(),	// yMax
			-std::numeric_limits<float>::lowest(),	// zMin
			std::numeric_limits<float>::lowest(),	// zMax
		};

		BoundingBox* bb = AABB.get();

		float x[2] = { bb->xMin, bb->xMax };
		float y[2] = { bb->yMin, bb->yMax };
		float z[2] = { bb->zMin, bb->zMax };

		for (auto xx : x) {
			for (auto yy : y) {
				for (auto zz : z) {
					XMMATRIX posMat;
					posMat._11 = xx;
					posMat._12 = yy;
					posMat._13 = zz;
					posMat._14 = 1;

					posMat = XMMatrixMultiply(posMat, matWorld);

					boundingBox.xMin = (((boundingBox.xMin) < (posMat._11)) ? (boundingBox.xMin) : (posMat._11));
					boundingBox.yMin = (((boundingBox.yMin) < (posMat._12)) ? (boundingBox.yMin) : (posMat._12));
					boundingBox.zMin = (((boundingBox.zMin) < (posMat._13)) ? (boundingBox.zMin) : (posMat._13));

					boundingBox.xMax = (((boundingBox.xMax) > (posMat._11)) ? (boundingBox.xMax) : (posMat._11));
					boundingBox.yMax = (((boundingBox.yMax) > (posMat._12)) ? (boundingBox.yMax) : (posMat._12));
					boundingBox.zMax = (((boundingBox.zMax) > (posMat._13)) ? (boundingBox.zMax) : (posMat._13));// beurk std::min marche pas

				}
			}
			SetBoundingBoxWorld(std::make_unique<BoundingBox>(boundingBox));
		}
	}
}