#include "stdafx.h"
#include "Sphere.h"

#include "MoteurWindows.h" 
#include "CameraManager.h" 
#include "resource.h" 
#include "util.h" 

namespace PM3D
{
	struct ShadersParams
	{
		XMMATRIX matWorldViewProj; // la matrice totale 
		XMMATRIX matWorld; // matrice de transformation dans le monde 
		XMVECTOR vLumiere; // la position de la source d’éclairage (Point) 
		XMVECTOR vCamera; // la position de la caméra 
		XMVECTOR vAEcl; // la valeur ambiante de l’éclairage 
		XMVECTOR vAMat; // la valeur ambiante du matériau 
		XMVECTOR vDEcl; // la valeur diffuse de l’éclairage 
		XMVECTOR vDMat; // la valeur diffuse du matériau 
	};

	Sphere::~Sphere()
	{
		DXRelacher(pPixelShader);
		DXRelacher(pConstantBuffer);
		DXRelacher(pVertexLayout);
		DXRelacher(pVertexShader);
		DXRelacher(pIndexBuffer);
		DXRelacher(pVertexBuffer);
	}

	// FONCTION : CBloc, constructeur paramétré 
	// BUT : Constructeur d’une classe de bloc 
	// PARAMÈTRES: 
	// dx, dy, dz:dimension en x, y, et z 
	// pDispositif: pointeur sur notre objet dispositif 
	Sphere::Sphere(DispositifD3D11* pDispositif_)
		: pDispositif(pDispositif_) // Prendre en note le dispositif 
	{
		LatLines = 20;
		LongLines = 20;

		NumSphereVertices = ((LatLines - 2) * LongLines) + 2;
		NumSphereFaces = ((LatLines - 3) * (LongLines) * 2) + (LongLines * 2);

		float sphereYaw = 0.0f;
		float spherePitch = 0.0f;

		sommets = new Sommet[NumSphereVertices];
		index_bloc = new uint32_t[NumSphereFaces * 3];


		XMMATRIX Rotationx;
		XMMATRIX Rotationy;

		XMVECTOR currVertPos = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);

		sommets[0] = Sommet(XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT3(0.0f, 1.0f, 0.0f));

		for (DWORD i = 0; i < LatLines - 2; ++i)
		{
			spherePitch = (i + 1) * (3.14 / (LatLines - 1));
			Rotationx = XMMatrixRotationX(spherePitch);
			for (DWORD j = 0; j < LongLines; ++j)
			{
				sphereYaw = j * (6.28 / (LongLines));
				Rotationy = XMMatrixRotationZ(sphereYaw);
				currVertPos = XMVector3TransformNormal(XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f), (Rotationx * Rotationy));
				currVertPos = XMVector3Normalize(currVertPos);
				sommets[i * LongLines + j + 1] = Sommet(XMFLOAT3(XMVectorGetX(currVertPos), XMVectorGetY(currVertPos), XMVectorGetZ(currVertPos)), XMFLOAT3(1.0f, 1.0f, 1.0f));
			}
		}

		sommets[NumSphereVertices - 1] = Sommet(XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT3(0.0f, -1.0f, 0.0f));


		int k = 0;
		for (DWORD l = 0; l < LongLines - 1; ++l)
		{
			index_bloc[k] = 0;
			index_bloc[k + 1] = l + 1;
			index_bloc[k + 2] = l + 2;
			k += 3;
		}

		index_bloc[k] = 0;
		index_bloc[k + 1] = LongLines;
		index_bloc[k + 2] = 1;
		k += 3;

		for (DWORD i = 0; i < LatLines - 3; ++i)
		{
			for (DWORD j = 0; j < LongLines - 1; ++j)
			{
				index_bloc[k] = i * LongLines + j + 1;
				index_bloc[k + 1] = i * LongLines + j + 2;
				index_bloc[k + 2] = (i + 1) * LongLines + j + 1;

				index_bloc[k + 3] = (i + 1) * LongLines + j + 1;
				index_bloc[k + 4] = i * LongLines + j + 2;
				index_bloc[k + 5] = (i + 1) * LongLines + j + 2;

				k += 6; // next quad
			}

			index_bloc[k] = (i * LongLines) + LongLines;
			index_bloc[k + 1] = (i * LongLines) + 1;
			index_bloc[k + 2] = ((i + 1) * LongLines) + LongLines;

			index_bloc[k + 3] = ((i + 1) * LongLines) + LongLines;
			index_bloc[k + 4] = (i * LongLines) + 1;
			index_bloc[k + 5] = ((i + 1) * LongLines) + 1;

			k += 6;
		}

		for (DWORD l = 0; l < LongLines - 1; ++l)
		{
			index_bloc[k] = NumSphereVertices - 1;
			index_bloc[k + 1] = (NumSphereVertices - 1) - (l + 1);
			index_bloc[k + 2] = (NumSphereVertices - 1) - (l + 2);
			k += 3;
		}

		index_bloc[k] = NumSphereVertices - 1;
		index_bloc[k + 1] = (NumSphereVertices - 1) - LongLines;
		index_bloc[k + 2] = NumSphereVertices - 2;

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(Sommet) * NumSphereVertices;
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = sommets;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pVertexBuffer),
			0);

		// Création de l’index buffer et copie des indices 
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = 3 * sizeof(uint32_t) * NumSphereFaces;
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;

		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_bloc;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pIndexBuffer),
			0);

		InitEffet();
		matWorld = XMMatrixIdentity();
		matWorld = XMMatrixMultiply(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET), matWorld);
	}

	void Sphere::InitShaders()
	{
		// Compilation et chargement du vertex shader 
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();
		ID3DBlob* pVSBlob = nullptr;

		DXEssayer(D3DCompileFromFile(L"MiniPhong.vhl",
			NULL, NULL,
			"MiniPhongVS",
			"vs_5_0",
			D3DCOMPILE_ENABLE_STRICTNESS,
			0,
			&pVSBlob,
			NULL), DXE_FICHIER_VS);

		DXEssayer(pD3DDevice->CreateVertexShader(pVSBlob->GetBufferPointer(),
			pVSBlob->GetBufferSize(),
			nullptr,
			&pVertexShader),
			0);

		// Créer l’organisation des sommets 
		pVertexLayout = nullptr;

		DXEssayer(pD3DDevice->CreateInputLayout(Sommet::layout,
			Sommet::numElements,
			pVSBlob->GetBufferPointer(),
			pVSBlob->GetBufferSize(),
			&pVertexLayout),
			0);
		pVSBlob->Release(); // On n’a plus besoin du blob

		// Création d’un tampon pour les constantes du VS 
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(ShadersParams);
		bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bd.CPUAccessFlags = 0;
		pD3DDevice->CreateBuffer(&bd, nullptr, &pConstantBuffer);

		// Compilation et chargement du pixel shader 
		ID3DBlob* pPSBlob = nullptr;
		DXEssayer(D3DCompileFromFile(L"MiniPhong.phl",
			NULL, NULL,
			"MiniPhongPS",
			"ps_5_0",
			D3DCOMPILE_ENABLE_STRICTNESS,
			0,
			&pPSBlob,
			NULL), DXE_FICHIER_PS);

		DXEssayer(pD3DDevice->CreatePixelShader(pPSBlob->GetBufferPointer(),
			pPSBlob->GetBufferSize(),
			nullptr,
			&pPixelShader),
			0);
		pPSBlob->Release(); // On n’a plus besoin du blob 
	}

	void Sphere::Anime(float tempsEcoule)
	{
		rotation = rotation + ((XM_PI * 2.0f) / 3.0f * tempsEcoule);


		// modifier la matrice de l’objet bloc 
		//matWorld = XMMatrixRotationX(rotation);
		//matWorld = XMMatrixMultiply(XMMatrixScaling(10.0, 10.0, 10.0), matWorld);
	}

	void Sphere::Draw()
	{
		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();

		// Choisir la topologie des primitives 
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// Source des sommets 
		const UINT stride = sizeof(Sommet);
		const UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride, &offset);

		// Source des index 
		pImmediateContext->IASetIndexBuffer(pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);

		// input layout des sommets 
		pImmediateContext->IASetInputLayout(pVertexLayout);

		// Activer le VS 
		pImmediateContext->VSSetShader(pVertexShader, nullptr, 0);

		// Initialiser et sélectionner les « constantes » du VS
		ShadersParams sp;
		XMMATRIX viewProj;

		// On récupère la bonne MatViewProj en fonction de caméra actuel du moteur
		viewProj = CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();

		sp.matWorldViewProj = XMMatrixTranspose(matWorld * viewProj);
		sp.matWorld = XMMatrixTranspose(matWorld);

		sp.vLumiere = XMVectorSet(INIT_X_POS_SUNLIGHT, INIT_Y_POS_SUNLIGHT, INIT_Z_POS_SUNLIGHT, INIT_W_POS_SUNLIGHT);
		sp.vCamera	= XMVectorSet(INIT_X_POS_CAM, INIT_Y_POS_CAM, INIT_Z_POS_CAM, INIT_W_POS_CAM);
		sp.vAEcl	= XMVectorSet(INIT_X_VALUE_AMBIENT, INIT_Y_VALUE_AMBIENT, INIT_Z_VALUE_AMBIENT, INIT_W_VALUE_AMBIENT);
		sp.vDEcl	= XMVectorSet(INIT_X_VALUE_DIFFUSE, INIT_Y_VALUE_DIFFUSE, INIT_Z_VALUE_DIFFUSE, INIT_W_VALUE_DIFFUSE);

		//sp.vAMat = XMVectorSet(1.0f, 0.0f, 0.0f, 1.0f);
		sp.vAMat = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		//sp.vDMat = XMVectorSet(1.0f, 0.0f, 0.0f, 1.0f);
		sp.vDMat = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);

		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer);

		// Activation de la texture 
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		variableTexture->SetResource(pTextureD3D);
		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);

		// **** Rendu de l’objet 
		pPasse->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(sizeof(uint32_t) * NumSphereFaces * 3, 0, 0);
	}

	void Sphere::InitEffet()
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
		pD3DDevice->CreateBuffer(&bd, NULL, &pConstantBuffer);

		// Pour l’effet 
		ID3DBlob* pFXBlob = NULL;

		DXEssayer(D3DCompileFromFile(L"MiniPhong.fx", 0, 0, 0,
			"fx_5_0", 0, 0,
			&pFXBlob, 0),
			0);

		D3DX11CreateEffectFromMemory(pFXBlob->GetBufferPointer(),
			pFXBlob->GetBufferSize(),
			0,
			pD3DDevice,
			&pEffet);
		pFXBlob->Release();

		pTechnique = pEffet->GetTechniqueByIndex(0);
		pPasse = pTechnique->GetPassByIndex(0);
		// Créer l’organisation des sommets pour le VS de notre effet 
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPasse->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex,
			&effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		unsigned vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = NULL;
		DXEssayer(pD3DDevice->CreateInputLayout(Sommet::layout,
			Sommet::numElements,
			vsCodePtr,
			vsCodeLen,
			&pVertexLayout),
			DXE_CREATIONLAYOUT);

		// Initialisation des paramètres de sampling de la texture 
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.MipLODBias = 0.0f;
		samplerDesc.MaxAnisotropy = 1;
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

	void Sphere::SetTexture(Texture* pTexture)
	{
		pTextureD3D = pTexture->GetD3DTexture();
	}
}