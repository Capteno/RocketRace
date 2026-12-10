#include "stdafx.h"
#include "UI/SpriteRenderer.h"

#include "Camera/CameraManager.h"
#include "Core/WindowsEngine.h"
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
	SpriteVertex SpriteRenderer::verts[6] = {
		SpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		SpriteVertex(XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f)),
		SpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		SpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		SpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		SpriteVertex(XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f))
	};

	SpriteRenderer::SpriteRenderer(std::string s)
	{
		device = WindowsEngine::GetInstance().GetDevice();

		shaderName = s;
		// Création du vertex buffer et copie des sommets
		ID3D11Device* d3dDevice = device->GetD3DDevice();
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(verts);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;
		D3D11_SUBRESOURCE_DATA initData;
		ZeroMemory(&initData, sizeof(initData));
		initData.pSysMem = verts;
		vertexBuffer = DXCreate::Buffer(d3dDevice, bd, &initData, DXE_CREATIONVERTEXBUFFER);
		// Initialisation de l’effet
		InitEffect();
	}
	void SpriteRenderer::InitEffect()
	{
		constantBuffer = DXCreate::CreateConstantBuffer<ShadersParams>(device->GetD3DDevice());

		// Pour l’effet
		effect = ShaderManager::GetInstance().GetShader<SpriteVertex>(shaderName).GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<SpriteVertex>(shaderName).GetInputLayout();
		technique = effect->GetTechniqueByIndex(0);
		pass = technique->GetPassByIndex(0);
	}

	void SpriteRenderer::Draw()
	{
		// Obtenir le contexte
		ID3D11DeviceContext* immediateContext =
			device->GetImmediateContext();
		// Choisir la topologie des primitives
		immediateContext->IASetPrimitiveTopology(
			D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// Source des sommets
		UINT stride = sizeof(SpriteVertex);
		constexpr UINT offset = 0;
		immediateContext->IASetVertexBuffers(0, 1, vertexBuffer.GetAddressOf(), &stride,
			&offset);
		// input layout des sommets
		immediateContext->IASetInputLayout(vertexLayout);
		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = effect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, device->GetSamplerState());
		ID3DX11EffectConstantBuffer* cb =
			effect->GetConstantBufferByName("param");
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture =
			effect->GetVariableByName("textureEntree")->AsShaderResource();
		device->EnableAlphaBlend();
		device->DisableDepthBuffer();
		// Faire le rendu de tous nos sprites
		for (int i = 0; i < tabSprites.size(); ++i)
		{
			if (tabSprites[i].second) {//On regarde si le sprite doit être affiché
				// Initialiser et sélectionner les « constantes » de l’effet
				ShadersParams sp;
				sp.matWVP = XMMatrixTranspose(tabSprites[i].first->matScaling * tabSprites[i].first->matRotation *
					tabSprites[i].first->matTranslation);
				sp.percentage = tabSprites[i].first->val;
				if (tabSprites[i].first->isPanel) {
					const XMMATRIX& viewProj =
						CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
					sp.matWVP *= viewProj;
				}
				immediateContext->UpdateSubresource(constantBuffer.Get(), 0, nullptr,
					&sp, 0, 0);
				cb->SetConstantBuffer(constantBuffer.Get());
				// Activation de la texture
				variableTexture->SetResource(tabSprites[i].first->textureD3D);
				pass->Apply(0, immediateContext);
				// **** Rendu de l’objet
				immediateContext->Draw(6, 0);
			}
		}
		device->DisableAlphaBlend();
		device->EnableDepthBuffer();
	}

	size_t SpriteRenderer::AddSprite(std::string textureName,
		int requestedX, int requestedY,
		int requestedDx, int requestedDy)
	{
		float x, y, dx, dy;
		float factorX, factorY;
		
		std::wstring ws(textureName.begin(), textureName.end());
		std::unique_ptr<Sprite> sprite = std::make_unique<Sprite>();
		sprite->textureD3D =
			TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
		// Obtenir les dimensions de la texture si requestedDx et requestedDy sont à 0;
		if (requestedDx == 0 && requestedDy == 0)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(sprite->textureD3D, 0)->GetDesc(&desc);
			dx = static_cast<float>(desc.Width);
			dy = static_cast<float>(desc.Height);
		}
		else
		{
			dx = static_cast<float>(requestedDx);
			dy = static_cast<float>(requestedDy);
		}
		// Dimension en facteur
		factorX = dx * 2.0f / device->GetWidth();
		factorY = dy * 2.0f / device->GetHeight();
		// Position en coordonnées logiques
		// 0,0 pixel = -1,1
		x = static_cast<float>(requestedX);
		y = static_cast<float>(requestedY);
		float posX = x * 2.0f / device->GetWidth() - 1.0f;
		float posY = 1.0f - y * 2.0f / device->GetHeight();
		sprite->matScaling = XMMatrixScaling(factorX, factorY, 1.0f);
		sprite->matRotation = XMMatrixIdentity();
		sprite->matTranslation = XMMatrixTranslation(posX, posY, 0.0f);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(sprite), true });
		return n;
	}
	size_t SpriteRenderer::AddPanel(const std::string& textureName,
		const XMFLOAT3& position,
		float requestedDx, float requestedDy)
	{
		// Initialisation de la texture
		std::wstring ws(textureName.begin(), textureName.end());
		std::unique_ptr<Panel> panel = std::make_unique<Panel>();
		panel->textureD3D =
			TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
		// Obtenir la dimension de la texture si requestedDx et requestedDy sont à 0;
		if (requestedDx == 0.0f && requestedDy == 0.0f)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(panel->textureD3D, 0)->GetDesc(&desc);
			panel->dimension.x = static_cast<float>(desc.Width);
			panel->dimension.y = static_cast<float>(desc.Height);
			// Dimension en facteur
			panel->dimension.x = panel->dimension.x * 2.0f / device->GetWidth();
			panel->dimension.y = panel->dimension.y * 2.0f / device->GetHeight();
		}
		else
		{
			panel->dimension.x = static_cast<float>(requestedDx);
			panel->dimension.y = static_cast<float>(requestedDy);
		}
		// Position en coordonnées du monde
		panel->position = position;
		panel->matScaling = XMMatrixScaling(panel->dimension.x, panel->dimension.y, 1.0f);
		panel->matRotation = XMMatrixIdentity();
		panel->matTranslation = XMMatrixTranslation(panel->position.x, panel->position.y, panel->position.z);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(panel), true });
		return n;
	}
	size_t SpriteRenderer::AddSpriteText(
		ID3D11ShaderResourceView* texture, int requestedX, int requestedY)
	{
		std::unique_ptr<Sprite> sprite = std::make_unique<Sprite>();
		sprite->textureD3D = texture;
		// Obtenir la dimension de la texture;
		D3D11_TEXTURE2D_DESC desc;
		DXCreate::TextureFromView(sprite->textureD3D, 0)->GetDesc(&desc);
		const float dx = static_cast<float>(desc.Width);
		const float dy = static_cast<float>(desc.Height);
		// Dimension en facteur
		const float factorX = dx * 2.0f / device->GetWidth();
		const float factorY = dy * 2.0f / device->GetHeight();
		// Position en coordonnées logiques, 0,0 pixel = -1,1
		const float x = static_cast<float>(requestedX);
		const float y = static_cast<float>(requestedY);
		const float posX = x * 2.0f / device->GetWidth() - 1.0f;
		const float posY = 1.0f - y * 2.0f / device->GetHeight();
		sprite->matScaling = XMMatrixScaling(factorX, factorY, 1.0f);
		sprite->matRotation = XMMatrixIdentity();
		sprite->matTranslation = XMMatrixTranslation(posX, posY, 0.0f);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(sprite), true });
		return n;
	}

}