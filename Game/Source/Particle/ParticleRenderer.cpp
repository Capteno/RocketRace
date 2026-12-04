#include "stdafx.h"
#include "Particle/ParticleRenderer.h"

#include "Camera/CameraManager.h"
#include "Effects/ShaderManager.h"
#include "Render/Texture/TextureManager.h"
#include "Resources/resource.h"
#include "UI/SpriteRenderer.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <memory>
#include <string>

using namespace DirectX;
namespace RocketRace
{
	CSpriteVertex ParticleRenderer::verts[6] = {
		CSpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		CSpriteVertex(XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f)),
		CSpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		CSpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		CSpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		CSpriteVertex(XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f))
	};

	ParticleRenderer::ParticleRenderer()
	{
		ID3D11Device* pD3DDevice = pDevice->GetD3DDevice();
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(verts);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;
		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = verts;
		pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONVERTEXBUFFER);
		// Initialisation de l’effet
		InitEffect();
	}
	void ParticleRenderer::InitEffect()
	{
		// Compilation et chargement du vertex shader
		ID3D11Device* pD3DDevice = pDevice->GetD3DDevice();
		// Création d’un tampon pour les constantes de l’effet
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(ShadersParams);
		bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bd.CPUAccessFlags = 0;
		pConstantBuffer = DXCreate::Buffer(pD3DDevice, bd, nullptr, 0);

		// Pour l’effet
		pEffect = ShaderManager::GetInstance().GetShader("Sprite1").GetEffect();
		pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);

		// Créer l’organisation des sommets pour le VS de notre effet
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPass->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2; effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex,
			&effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const unsigned vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = DXCreate::InputLayout(pD3DDevice,
			CSpriteVertex::layout,
			CSpriteVertex::numElements,
			vsCodePtr,
			vsCodeLen,
			DXE_CREATIONLAYOUT);

		// Initialisation des paramètres de sampling de la texture
		CreateSamplerState();
	}

	void ParticleRenderer::Draw()
	{
		unsigned int stride;
		unsigned int offset;

		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext =
			pDevice->GetImmediateContext();
		ShadersParams sp{};
		//sp.matWVP = XMMatrixTranspose(tabSprites[i].first->matPosDim/* * rotation*/ * viewProj);
		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr,
			&sp, 0, 0);
		ID3DX11EffectConstantBuffer* pCB =
			pEffect->GetConstantBufferByName("param");
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture =
			pEffect->GetVariableByName("textureEntree")->AsShaderResource();
		pCB->SetConstantBuffer(pConstantBuffer.Get());

		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(
			D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// Source des sommets
		stride = sizeof(CSpriteVertex);
		offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride,
			&offset);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout.Get());
		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());
		/*ID3DX11EffectConstantBuffer**/ pCB =
			pEffect->GetConstantBufferByName("param");
		/*ID3DX11EffectShaderResourceVariable**/ variableTexture;
		variableTexture =
			pEffect->GetVariableByName("textureEntree")->AsShaderResource();
		const XMMATRIX& viewProj =
			CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
		
		// Faire le rendu de tous nos sprites
		for (int i = 0; i < tabSprites.size(); ++i)
		{
			if (tabSprites[i].second) {//On regarde si le sprite doit être affiché
				// Initialiser et sélectionner les « constantes » de l’effet
				XMVECTOR dirToCamera = -XMVector3Normalize(CameraManager::GetInstance().GetCurrentCamera()->GetPosition() - tabSprites[i].first->position);
				//const XMMATRIX& rotation = XMMatrixLookToLH(tabSprites[i].first->position, dirToCamera, -tabSprites[i].first->position);
				XMVECTOR right = XMVector3Cross(dirToCamera, CameraManager::GetInstance().GetCurrentCamera()->GetUp());
				auto up = XMVector3Cross(dirToCamera, right);
				auto rotation = XMMATRIX(
					right,    // Colonne 1 : Right
					up,       // Colonne 2 : Up
					dirToCamera,  // Colonne 3 : Forward
					XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f) // Colonne 4 : Translation (0)
				);

				sp.matWVP = XMMatrixTranspose(tabSprites[i].first->matScaling * rotation* tabSprites[i].first->matTranslation * viewProj);
				pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr,
					&sp, 0, 0);
				pCB->SetConstantBuffer(pConstantBuffer.Get());
				// Activation de la texture
				variableTexture->SetResource(tabSprites[i].first->pTextureD3D);
				pPass->Apply(0, pImmediateContext);
				// **** Rendu de l’objet
				pImmediateContext->Draw(6, 0);
			}
		}
	}

	size_t ParticleRenderer::AddPanel(const std::string& TextureName,
		const XMFLOAT3& _position,
		float _dx, float _dy)
	{
		// Initialisation de la texture
		std::wstring ws(TextureName.begin(), TextureName.end());
		std::unique_ptr<CPanel> pPanel = std::make_unique<CPanel>();
		pPanel->pTextureD3D =
			TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
		// Obtenir la dimension de la texture si _dx et _dy sont à 0;
		if (_dx == 0.0f && _dy == 0.0f)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(pPanel->pTextureD3D, 0)->GetDesc(&desc);
			pPanel->dimension.x = static_cast<float>(desc.Width);
			pPanel->dimension.y = static_cast<float>(desc.Height);
			// Dimension en facteur
			pPanel->dimension.x = pPanel->dimension.x * 2.0f / pDevice->GetWidth();
			pPanel->dimension.y = pPanel->dimension.y * 2.0f / pDevice->GetHeight();
		}
		else
		{
			pPanel->dimension.x = static_cast<float>(_dx);
			pPanel->dimension.y = static_cast<float>(_dy);
		}
		// Position en coordonnées du monde
		pPanel->position = XMVectorSet(_position.x, _position.y, _position.z, 1);
		pPanel->matScaling = XMMatrixScaling(pPanel->dimension.x,
			pPanel->dimension.y, 1.0f);
		pPanel->matTranslation = XMMatrixTranslation(_position.x, _position.y, _position.z);
		pPanel->matPosDim = XMMatrixScaling(pPanel->dimension.x,
			pPanel->dimension.y, 1.0f) *
			XMMatrixTranslation(_position.x, _position.y, _position.z);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pPanel), true });
		return n;
	}
	
}