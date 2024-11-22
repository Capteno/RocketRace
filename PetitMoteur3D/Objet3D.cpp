#include "stdafx.h"


#include "moteurWindows.h"
#include "Objet3D.h"

namespace PM3D
{
	Objet3D::Objet3D() { pDispositif = MoteurWindows::GetInstance().GetDispositif(); }

	void Objet3D::InitBoundingBox(unsigned int nbrSommets) {

		nbSommets = nbrSommets;
		BoundingBox boundingBox = {
			-std::numeric_limits<float>::lowest(),	// xMin
			std::numeric_limits<float>::lowest(), 	// xMax
			-std::numeric_limits<float>::lowest(),	// yMin
			std::numeric_limits<float>::lowest(),	// yMax
			-std::numeric_limits<float>::lowest(),	// zMin
			std::numeric_limits<float>::lowest(),	// zMax
		};

		for (size_t i = 0; i < nbrSommets; ++i) { // creer AABB de l'objet avec les coordonnées maximales et minimales de ses sommets
			const Sommet vertex = vertices[i];
			const DirectX::XMFLOAT3& pos = vertex.GetPosition();
			XMMATRIX posMat;
			posMat._11 = pos.x;
			posMat._12 = pos.y;
			posMat._13 = pos.z;
			posMat._14 = 1;

			posMat = XMMatrixMultiply(posMat, matWorld);

			boundingBox.xMin = (((boundingBox.xMin) < (posMat._11)) ? (boundingBox.xMin) : (posMat._11));
			boundingBox.yMin = (((boundingBox.yMin) < (posMat._12)) ? (boundingBox.yMin) : (posMat._12));
			boundingBox.zMin = (((boundingBox.zMin) < (posMat._13)) ? (boundingBox.zMin) : (posMat._13));

			boundingBox.xMax = (((boundingBox.xMax) > (posMat._11)) ? (boundingBox.xMax) : (posMat._11));
			boundingBox.yMax = (((boundingBox.yMax) > (posMat._12)) ? (boundingBox.yMax) : (posMat._12));
			boundingBox.zMax = (((boundingBox.zMax) > (posMat._13)) ? (boundingBox.zMax) : (posMat._13));// beurk std::min marche pas
		}
		SetBoundingBox(std::make_unique<BoundingBox>(boundingBox));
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
		pD3DDevice->CreateSamplerState(&samplerDesc, &pSampleState);
	}
}