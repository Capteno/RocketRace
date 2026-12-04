#include "stdafx.h"
#include "UI/SpriteRenderer.h"

#include "Camera/CameraManager.h"
#include "Effects/ShaderManager.h"
#include "Render/Texture/TextureManager.h"
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <memory>
#include <string>

using namespace DirectX;
namespace RocketRace
{
	// Definir l’organisation de notre sommet
	D3D11_INPUT_ELEMENT_DESC CSpriteVertex::layout[] =
	{
	{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
	D3D11_INPUT_PER_VERTEX_DATA, 0},
	{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12,
	D3D11_INPUT_PER_VERTEX_DATA, 0}
	};
	UINT CSpriteVertex::numElements = ARRAYSIZE(layout);
	CSpriteVertex SpriteRenderer::verts[6] = {
		CSpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		CSpriteVertex(XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f)),
		CSpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		CSpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		CSpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		CSpriteVertex(XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f))
	};

	SpriteRenderer::SpriteRenderer(std::string s)
	{
		shaderName = s;
		// Création du vertex buffer et copie des sommets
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
	void SpriteRenderer::InitEffect()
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
		pEffect = ShaderManager::GetInstance().GetShader(shaderName).GetEffect();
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

	void SpriteRenderer::Draw()
	{
		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext =
			pDevice->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(
			D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// Source des sommets
		UINT stride = sizeof(CSpriteVertex);
		constexpr UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride,
			&offset);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout.Get());
		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());
		ID3DX11EffectConstantBuffer* pCB =
			pEffect->GetConstantBufferByName("param");
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture =
			pEffect->GetVariableByName("textureEntree")->AsShaderResource();
		pDevice->EnableAlphaBlend();
		pDevice->DisableDepthBuffer();
		// Faire le rendu de tous nos sprites
		for (int i = 0; i < tabSprites.size(); ++i)
		{
			if (tabSprites[i].second) {//On regarde si le sprite doit être affiché
				// Initialiser et sélectionner les « constantes » de l’effet
				ShadersParams sp;
				sp.matWVP = XMMatrixTranspose(tabSprites[i].first->matScaling * tabSprites[i].first->matRotation *
					tabSprites[i].first->matTranslation);
				sp.percentage = tabSprites[i].first->val;
				if (tabSprites[i].first->bPanel) {
					const XMMATRIX& viewProj =
						CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
					sp.matWVP *= viewProj;
				}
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
		pDevice->DisableAlphaBlend();
		pDevice->EnableDepthBuffer();
	}

	size_t SpriteRenderer::AddSprite(std::string TextureName,
		int _x, int _y,
		int _dx, int _dy)
	{
		float x, y, dx, dy;
		float factorX, factorY;
		
		std::wstring ws(TextureName.begin(), TextureName.end());
		std::unique_ptr<CSprite> pSprite = std::make_unique<CSprite>();;
		pSprite->pTextureD3D =
			TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
		// Obtenir les dimensions de la texture si _dx et _dy sont à 0;
		if (_dx == 0 && _dy == 0)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(pSprite->pTextureD3D, 0)->GetDesc(&desc);
			dx = static_cast<float>(desc.Width);
			dy = static_cast<float>(desc.Height);
		}
		else
		{
			dx = static_cast<float>(_dx);
			dy = static_cast<float>(_dy);
		}
		// Dimension en facteur
		factorX = dx * 2.0f / pDevice->GetWidth();
		factorY = dy * 2.0f / pDevice->GetHeight();
		// Position en coordonnées logiques
		// 0,0 pixel = -1,1
		x = static_cast<float>(_x);
		y = static_cast<float>(_y);
		float posX = x * 2.0f / pDevice->GetWidth() - 1.0f;
		float posY = 1.0f - y * 2.0f / pDevice->GetHeight();
		pSprite->matScaling = XMMatrixScaling(factorX, factorY, 1.0f);
		pSprite->matRotation = XMMatrixIdentity();
		pSprite->matTranslation = XMMatrixTranslation(posX, posY, 0.0f);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pSprite), true });
		return n;
	}
	size_t SpriteRenderer::AddPanel(const std::string& TextureName,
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
		pPanel->position = _position;
		pPanel->matScaling = XMMatrixScaling(pPanel->dimension.x, pPanel->dimension.y, 1.0f);
		pPanel->matRotation = XMMatrixIdentity();
		pPanel->matTranslation = XMMatrixTranslation(pPanel->position.x, pPanel->position.y, pPanel->position.z);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pPanel), true });
		return n;
	}
	size_t SpriteRenderer::AddSpriteText(
		ID3D11ShaderResourceView* pTexture, int _x, int _y)
	{
		std::unique_ptr<CSprite> pSprite = std::make_unique<CSprite>();
		pSprite->pTextureD3D = pTexture;
		// Obtenir la dimension de la texture;
		D3D11_TEXTURE2D_DESC desc;
		DXCreate::TextureFromView(pSprite->pTextureD3D, 0)->GetDesc(&desc);
		const float dx = static_cast<float>(desc.Width);
		const float dy = static_cast<float>(desc.Height);
		// Dimension en facteur
		const float factorX = dx * 2.0f / pDevice->GetWidth();
		const float factorY = dy * 2.0f / pDevice->GetHeight();
		// Position en coordonnées logiques, 0,0 pixel = -1,1
		const float x = static_cast<float>(_x);
		const float y = static_cast<float>(_y);
		const float posX = x * 2.0f / pDevice->GetWidth() - 1.0f;
		const float posY = 1.0f - y * 2.0f / pDevice->GetHeight();
		pSprite->matScaling = XMMatrixScaling(factorX, factorY, 1.0f);
		pSprite->matRotation = XMMatrixIdentity();
		pSprite->matTranslation = XMMatrixTranslation(posX, posY, 0.0f);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pSprite), true });
		return n;
	}

}