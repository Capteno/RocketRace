#include "StdAfx.h"
#include "AfficheurSprite.h"
#include "resource.h"
#include "MoteurWindows.h"
#include "util.h"
namespace PM3D
{
	// Definir l’organisation de notre sommet
	D3D11_INPUT_ELEMENT_DESC CSommetSprite::layout[] =
	{
	{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
	D3D11_INPUT_PER_VERTEX_DATA, 0},
	{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12,
	D3D11_INPUT_PER_VERTEX_DATA, 0}
	};
	UINT CSommetSprite::numElements = ARRAYSIZE(layout);
	CSommetSprite AfficheurSprite::sommets[6] = {
		CSommetSprite(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		CSommetSprite(XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f)),
		CSommetSprite(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		CSommetSprite(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		CSommetSprite(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		CSommetSprite(XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f))
	};

	AfficheurSprite::AfficheurSprite(string s)
	{
		shaderName = s;
		// Création du vertex buffer et copie des sommets
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(sommets);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;
		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = sommets;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pVertexBuffer),
			DXE_CREATIONVERTEXBUFFER);
		// Initialisation de l’effet
		InitEffet();
	}
	void AfficheurSprite::InitEffet()
	{
		// Compilation et chargement du vertex shader
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();
		// Création d’un tampon pour les constantes de l’effet
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(ShadersParams);
		bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bd.CPUAccessFlags = 0;
		pD3DDevice->CreateBuffer(&bd, nullptr, &pConstantBuffer);

		// Pour l’effet
		pEffet = ShaderManager::GetInstance().GetShader(shaderName)->GetEffet();
		pTechnique = pEffet->GetTechniqueByIndex(0);
		pPasse = pTechnique->GetPassByIndex(0);

		// Créer l’organisation des sommets pour le VS de notre effet
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPasse->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2; effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex,
			&effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const unsigned vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = nullptr;
		DXEssayer(pD3DDevice->CreateInputLayout(
			CSommetSprite::layout,
			CSommetSprite::numElements,
			vsCodePtr,
			vsCodeLen,
			&pVertexLayout),
			DXE_CREATIONLAYOUT);

		// Initialisation des paramètres de sampling de la texture
		CreateSamplerState();
	}

	AfficheurSprite::~AfficheurSprite()
	{
		DXRelacher(pConstantBuffer);
		DXRelacher(pSampleState);
		DXRelacher(pVertexLayout);
		DXRelacher(pVertexBuffer);
	}

	void AfficheurSprite::Draw()
	{
		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext =
			pDispositif->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(
			D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// Source des sommets
		UINT stride = sizeof(CSommetSprite);
		const UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride,
			&offset);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout);
		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);
		ID3DX11EffectConstantBuffer* pCB =
			pEffet->GetConstantBufferByName("param");
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture =
			pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		pDispositif->ActiverMelangeAlpha();
		pDispositif->DesactiverDepthBuffer();
		// Faire le rendu de tous nos sprites
		for (int i = 0; i < tabSprites.size(); ++i)
		{
			if (tabSprites[i].second) {//On regarde si le sprite doit être affiché
				// Initialiser et sélectionner les « constantes » de l’effet
				ShadersParams sp;
				sp.matWVP = XMMatrixTranspose(tabSprites[i].first->matScaling * tabSprites[i].first->matRotation *
					tabSprites[i].first->matTranslation);
				sp.percentage = 0.0f;
				if (MoteurWindows::GetInstance().GetGameState() == PAUSE || MoteurWindows::GetInstance().GetGameState() == GAME)
				{
					sp.percentage = SpaceManager::GetInstance().GetPercent();
				}
				if (tabSprites[i].first->bPanneau) {
					const XMMATRIX& viewProj =
						CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
					sp.matWVP *= viewProj;
				}
				pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr,
					&sp, 0, 0);
				pCB->SetConstantBuffer(pConstantBuffer);
				// Activation de la texture
				variableTexture->SetResource(tabSprites[i].first->pTextureD3D);
				pPasse->Apply(0, pImmediateContext);
				// **** Rendu de l’objet
				pImmediateContext->Draw(6, 0);
			}
		}
		pDispositif->DesactiverMelangeAlpha();
		pDispositif->ActiverDepthBuffer();
	}

	int AfficheurSprite::AjouterSprite(std::string NomTexture,
		int _x, int _y,
		int _dx, int _dy)
	{
		float x, y, dx, dy;
		float facteurX, facteurY;
		
		std::wstring ws(NomTexture.begin(), NomTexture.end());
		std::unique_ptr<CSprite> pSprite = std::make_unique<CSprite>();;
		pSprite->pTextureD3D =
			TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
		// Obtenir les dimensions de la texture si _dx et _dy sont à 0;
		if (_dx == 0 && _dy == 0)
		{
			ID3D11Resource* pResource;
			ID3D11Texture2D* pTextureInterface = 0;
			pSprite->pTextureD3D->GetResource(&pResource);
			pResource->QueryInterface<ID3D11Texture2D>(&pTextureInterface);
			D3D11_TEXTURE2D_DESC desc;
			pTextureInterface->GetDesc(&desc);
			DXRelacher(pResource);
			DXRelacher(pTextureInterface);
			dx = float(desc.Width);
			dy = float(desc.Height);
		}
		else
		{
			dx = float(_dx);
			dy = float(_dy);
		}
		// Dimension en facteur
		facteurX = dx * 2.0f / pDispositif->GetLargeur();
		facteurY = dy * 2.0f / pDispositif->GetHauteur();
		// Position en coordonnées logiques
		// 0,0 pixel = -1,1
		x = float(_x);
		y = float(_y);
		float posX = x * 2.0f / pDispositif->GetLargeur() - 1.0f;
		float posY = 1.0f - y * 2.0f / pDispositif->GetHauteur();
		pSprite->matScaling = XMMatrixScaling(facteurX, facteurY, 1.0f);
		pSprite->matRotation = XMMatrixIdentity();
		pSprite->matTranslation = XMMatrixTranslation(posX, posY, 0.0f);
		// On l’ajoute à notre vecteur
		int n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pSprite), true });
		return n;
	}
	int AfficheurSprite::AjouterPanneau(const std::string& NomTexture,
		const XMFLOAT3& _position,
		float _dx, float _dy)
	{
		// Initialisation de la texture
		std::wstring ws(NomTexture.begin(), NomTexture.end());
		std::unique_ptr<CPanneau> pPanneau = std::make_unique<CPanneau>();
		pPanneau->pTextureD3D =
			TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
		// Obtenir la dimension de la texture si _dx et _dy sont à 0;
		if (_dx == 0.0f && _dy == 0.0f)
		{
			ID3D11Resource* pResource;
			ID3D11Texture2D* pTextureInterface = 0;
			pPanneau->pTextureD3D->GetResource(&pResource);
			pResource->QueryInterface<ID3D11Texture2D>(&pTextureInterface);
			D3D11_TEXTURE2D_DESC desc;
			pTextureInterface->GetDesc(&desc);
			DXRelacher(pResource);
			DXRelacher(pTextureInterface);
			pPanneau->dimension.x = float(desc.Width);
			pPanneau->dimension.y = float(desc.Height);
			// Dimension en facteur
			pPanneau->dimension.x = pPanneau->dimension.x * 2.0f / pDispositif->GetLargeur();
			pPanneau->dimension.y = pPanneau->dimension.y * 2.0f / pDispositif->GetHauteur();
		}
		else
		{
			pPanneau->dimension.x = float(_dx);
			pPanneau->dimension.y = float(_dy);
		}
		// Position en coordonnées du monde
		pPanneau->position = _position;
		pPanneau->matScaling = XMMatrixScaling(pPanneau->dimension.x, pPanneau->dimension.y, 1.0f);
		pPanneau->matRotation = XMMatrixIdentity();
		pPanneau->matTranslation = XMMatrixTranslation(pPanneau->position.x, pPanneau->position.y, pPanneau->position.z);
		// On l’ajoute à notre vecteur
		int n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pPanneau), true });
		return n;
	}
	int AfficheurSprite::AjouterSpriteTexte(
		ID3D11ShaderResourceView* pTexture, int _x, int _y)
	{
		std::unique_ptr<CSprite> pSprite = std::make_unique<CSprite>();
		pSprite->pTextureD3D = pTexture;
		// Obtenir la dimension de la texture;
		ID3D11Resource* pResource;
		ID3D11Texture2D* pTextureInterface = 0;
		pSprite->pTextureD3D->GetResource(&pResource);
		pResource->QueryInterface<ID3D11Texture2D>(&pTextureInterface);
		D3D11_TEXTURE2D_DESC desc;
		pTextureInterface->GetDesc(&desc);
		DXRelacher(pResource);
		DXRelacher(pTextureInterface);
		const float dx = float(desc.Width);
		const float dy = float(desc.Height);
		// Dimension en facteur
		const float facteurX = dx * 2.0f / pDispositif->GetLargeur();
		const float facteurY = dy * 2.0f / pDispositif->GetHauteur();
		// Position en coordonnées logiques, 0,0 pixel = -1,1
		const float x = float(_x);
		const float y = float(_y);
		const float posX = x * 2.0f / pDispositif->GetLargeur() - 1.0f;
		const float posY = 1.0f - y * 2.0f / pDispositif->GetHauteur();
		pSprite->matScaling = XMMatrixScaling(facteurX, facteurY, 1.0f);
		pSprite->matRotation = XMMatrixIdentity();
		pSprite->matTranslation = XMMatrixTranslation(posX, posY, 0.0f);
		// On l’ajoute à notre vecteur
		int n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pSprite), true });
		return n;
	}

}