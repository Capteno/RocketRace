#include "stdafx.h"
#include "MeshObject/Objet3D.h"

#include "Core/MoteurWindows.h"
#include "Effet/ShaderManager.h"
#include "MeshObject/Sommet.h"
#include "Ressource/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <limits>
#include <memory>

using namespace DirectX;

namespace PM3D
{
	Objet3D::Objet3D() noexcept { pDispositif = MoteurWindows::GetInstance().GetDispositif(); }

	void Objet3D::InitEffet()
	{
		// Compilation et chargement du vertex shader
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();
		// Création d’un tampon pour les constantes du VS
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(ShadersParams);
		bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bd.CPUAccessFlags = 0;
		pConstantBuffer = DXCreate::Buffer(pD3DDevice, bd, nullptr, 0);

		pEffet = ShaderManager::GetInstance().GetShader("MiniPhongSMPCF").GetEffet();
		pTechnique = pEffet->GetTechniqueByIndex(0);
		pPasse = pTechnique->GetPassByIndex(0);

		pEffetSM = ShaderManager::GetInstance().GetShader("ShadowMap").GetEffet();
		pTechniqueSM = pEffetSM->GetTechniqueByIndex(0);
		pPasseSM = pTechniqueSM->GetPassByIndex(0);
		pPasseSMSpot = pTechniqueSM->GetPassByIndex(1);
		pPasseSMProj = pTechniqueSM->GetPassByIndex(2);

		// Créer l’organisation des sommets pour le VS de notre effet
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPasse->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex, &effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const uint32_t vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = DXCreate::InputLayout(pD3DDevice, Sommet::layout, Sommet::numElements, vsCodePtr, vsCodeLen, DXE_CREATIONLAYOUT);

		CreateSamplerState();
	}

	void Objet3D::InitBoundingBox(size_t nbrSommets) {

		nbSommets = nbrSommets;
		BoundingBox boundingBox = {
			-std::numeric_limits<float>::lowest(),	// xMin
			std::numeric_limits<float>::lowest(), 	// xMax
			-std::numeric_limits<float>::lowest(),	// yMin
			std::numeric_limits<float>::lowest(),	// yMax
			-std::numeric_limits<float>::lowest(),	// zMin
			std::numeric_limits<float>::lowest(),	// zMax
		};
		
		for (size_t i = 0; i < nbrSommets; ++i) {	// creer AABB de l'objet avec les coordonnées maximales et minimales de ses sommets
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

	void Objet3D::UpdateBoundingBoxWorld() {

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

	void Objet3D::CreateSamplerState()
	{
		ID3D11Device* pD3DDevice = MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice();

		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.MipLODBias = 0.0f;
		samplerDesc.MaxAnisotropy = 4;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.BorderColor[0] = 0;
		samplerDesc.BorderColor[1] = 0;
		samplerDesc.BorderColor[2] = 0;
		samplerDesc.BorderColor[3] = 0;
		samplerDesc.MinLOD = 0;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		// Création de l’état de sampling
		pSampleState = DXCreate::SamplerState(pD3DDevice, samplerDesc, 0);
	}
}