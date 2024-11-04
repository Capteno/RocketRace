#include "stdafx.h" 
#include "bloc.h" 
#include "sommetbloc.h" 
#include "MoteurWindows.h" 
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

	
	CBloc::~CBloc()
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
	CBloc::CBloc(const float dx, const float dy, const float dz,
		CDispositifD3D11* pDispositif_)
		: pDispositif(pDispositif_) // Prendre en note le dispositif 
	{
		rotation = 0.0f;

		// Les points 
		XMFLOAT3 point[8] =
		{
		XMFLOAT3(-dx / 2, dy / 2, -dz / 2),
		XMFLOAT3(dx / 2, dy / 2, -dz / 2),
		XMFLOAT3(dx / 2, -dy / 2, -dz / 2),
		XMFLOAT3(-dx / 2, -dy / 2, -dz / 2),
		XMFLOAT3(-dx / 2, dy / 2, dz / 2),
		XMFLOAT3(-dx / 2, -dy / 2, dz / 2),
		XMFLOAT3(dx / 2, -dy / 2, dz / 2),
		XMFLOAT3(dx / 2, dy / 2, dz / 2)
		};

		// Calculer les normales 
		XMFLOAT3 n0(0.0f, 0.0f, -1.0f); // devant 
		XMFLOAT3 n1(0.0f, 0.0f, 1.0f); // arrière 
		XMFLOAT3 n2(0.0f, -1.0f, 0.0f); // dessous 
		XMFLOAT3 n3(0.0f, 1.0f, 0.0f); // dessus 
		XMFLOAT3 n4(-1.0f, 0.0f, 0.0f); // face gauche 
		XMFLOAT3 n5(1.0f, 0.0f, 0.0f); // face droite 

		CSommetBloc sommets[24] =
		{
			// Le devant du bloc 
			CSommetBloc(point[0], n0, XMFLOAT2(0.0f, 0.0f)),
			CSommetBloc(point[1], n0, XMFLOAT2(1.0f, 0.0f)),
			CSommetBloc(point[2], n0, XMFLOAT2(1.0f, 1.0f)),
			CSommetBloc(point[3], n0, XMFLOAT2(0.0f, 1.0f)),
			// L’arrière du bloc 
			CSommetBloc(point[4], n1, XMFLOAT2(0.0f, 1.0f)),
			CSommetBloc(point[5], n1, XMFLOAT2(0.0f, 0.0f)),
			CSommetBloc(point[6], n1, XMFLOAT2(1.0f, 0.0f)),
			CSommetBloc(point[7], n1, XMFLOAT2(1.0f, 1.0f)),
			// Le dessous du bloc 
			CSommetBloc(point[3], n2, XMFLOAT2(0.0f, 0.0f)),
			CSommetBloc(point[2], n2, XMFLOAT2(1.0f, 0.0f)),
			CSommetBloc(point[6], n2, XMFLOAT2(1.0f, 1.0f)),
			CSommetBloc(point[5], n2, XMFLOAT2(0.0f, 1.0f)),
			// Le dessus du bloc 
			CSommetBloc(point[0], n3, XMFLOAT2(0.0f, 1.0f)),
			CSommetBloc(point[4], n3, XMFLOAT2(0.0f, 0.0f)),
			CSommetBloc(point[7], n3, XMFLOAT2(1.0f, 0.0f)),
			CSommetBloc(point[1], n3, XMFLOAT2(1.0f, 1.0f)),
			// La face gauche 
			CSommetBloc(point[0], n4, XMFLOAT2(0.0f, 0.0f)),
			CSommetBloc(point[3], n4, XMFLOAT2(1.0f, 0.0f)),
			CSommetBloc(point[5], n4, XMFLOAT2(1.0f, 1.0f)),
			CSommetBloc(point[4], n4, XMFLOAT2(0.0f, 1.0f)),
			// La face droite 
			CSommetBloc(point[1], n5, XMFLOAT2(0.0f, 0.0f)),
			CSommetBloc(point[7], n5, XMFLOAT2(1.0f, 0.0f)),
			CSommetBloc(point[6], n5, XMFLOAT2(1.0f, 1.0f)),
			CSommetBloc(point[2], n5, XMFLOAT2(0.0f, 1.0f))
		};

		uint16_t index_bloc[36] =
		{
			0,1,2, // devant 
			0,2,3, // devant 
			5,6,7, // arrière 
			5,7,4, // arrière 
			8,9,10, // dessous 
			8,10,11, // dessous 
			13,14,15, // dessus 
			13,15,12, // dessus 
			19,16,17, // gauche 
			19,17,18, // gauche 
			20,21,22, // droite 
			20,22,23 // droite 
		};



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
			0);

		// Création de l’index buffer et copie des indices 
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(index_bloc);
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_bloc;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pIndexBuffer),
			0);

		InitShaders();
		matWorld = XMMatrixIdentity();
	}

	void CBloc::InitShaders()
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

		DXEssayer(pD3DDevice->CreateInputLayout(CSommetBloc::layout,
			CSommetBloc::numElements,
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

	void CBloc::Anime(float tempsEcoule)
	{
		rotation = rotation + ((XM_PI * 2.0f) / 3.0f * tempsEcoule);
		// modifier la matrice de l’objet bloc 
		matWorld = XMMatrixRotationX(rotation);

	}

	void CBloc::Draw()
	{
		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();

		// Choisir la topologie des primitives 
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// Source des sommets 
		const UINT stride = sizeof(CSommetBloc);
		const UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride, &offset);

		// Source des index 
		pImmediateContext->IASetIndexBuffer(pIndexBuffer, DXGI_FORMAT_R16_UINT, 0);

		// input layout des sommets 
		pImmediateContext->IASetInputLayout(pVertexLayout);

		// Activer le VS 
		pImmediateContext->VSSetShader(pVertexShader, nullptr, 0);

		// Initialiser et sélectionner les « constantes » du VS
		ShadersParams sp;
		XMMATRIX viewProj;

		// On récupère la bonne MatViewProj en fonction de caméra actuel du moteur
		if(CMoteurWindows::GetInstance().GetTypeCurrentCamera() == FREE)
			viewProj = CMoteurWindows::GetInstance().GetFreeCamera()->GetMatViewProj();
		else
			viewProj = CMoteurWindows::GetInstance().GetLevelCamera()->GetMatViewProj();

		sp.matWorldViewProj = XMMatrixTranspose(matWorld * viewProj);
		sp.matWorld = XMMatrixTranspose(matWorld);

		sp.vLumiere = XMVectorSet(-10.0f, 10.0f, -10.0f, 1.0f);
		sp.vCamera = XMVectorSet(0.0f, 0.0f, -10.0f, 1.0f);
		sp.vAEcl = XMVectorSet(0.2f, 0.2f, 0.2f, 1.0f);
		sp.vAMat = XMVectorSet(1.0f, 0.0f, 0.0f, 1.0f);
		sp.vDEcl = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vDMat = XMVectorSet(1.0f, 0.0f, 0.0f, 1.0f);
		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0,
			0);
		pImmediateContext->VSSetConstantBuffers(0, 1, &pConstantBuffer);

		// Pas de Geometry Shader 
		pImmediateContext->GSSetShader(nullptr, nullptr, 0);

		// Activer le PS 
		pImmediateContext->PSSetShader(pPixelShader, nullptr, 0);
		pImmediateContext->PSSetConstantBuffers(0, 1, &pConstantBuffer);

		// **** Rendu de l’objet 
		pImmediateContext->DrawIndexed(sizeof(uint16_t) * 36, 0, 0);
	}
}