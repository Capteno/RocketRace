#include "stdafx.h"
#include "Terrain.h"
#include "sommetbloc.h"
#include "MoteurWindows.h"

#include <fstream>
#include <iostream>
using namespace std;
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
		XMVECTOR vSEcl; // la valeur spéculaire de l’éclairage
		XMVECTOR vSMat; // la valeur spéculaire du matériau
	};

	void CTerrain::ReadMesh() {
		string input;

		ifstream MyReadFile("heightmap1.txt");

		getline(MyReadFile, input);

		nPolygones = stoi(input);
		M = sqrt(nPolygones / 2) + 1;
		nSommets = M * M;

		index_bloc = new uint32_t[3 * nPolygones];
		sommets = new CSommetBloc[nSommets];

		getline(MyReadFile, input);
		int state = 0;
		string s = "";
		float buffer[6];
		int i = 0;
		for (auto c : input) {
			if (c == '(') {
				//state++;
			}
			else if (c == ')' || c == ';') {
				try {
					buffer[state] = stof(s);
				}
				catch (std::invalid_argument  const& ex) {
					std::cout << "#3: " << ex.what() << '\n';
					return;
				}
				;
				s = "";
				if (state == 5) {
					if (i % 4 == 0)
						sommets[i] = CSommetBloc(XMFLOAT3(buffer[0], buffer[2], buffer[1])
											, XMFLOAT3(buffer[3], buffer[5], buffer[4]), XMFLOAT2(0.0f, 0.0f));
					else if (i % 4 == 1)
						sommets[i] = CSommetBloc(XMFLOAT3(buffer[0], buffer[2], buffer[1])
							, XMFLOAT3(buffer[3], buffer[5], buffer[4]), XMFLOAT2(0.0f, 1.0f));
					else if (i % 4 == 2)
						sommets[i] = CSommetBloc(XMFLOAT3(buffer[0], buffer[2], buffer[1])
							, XMFLOAT3(buffer[3], buffer[5], buffer[4]), XMFLOAT2(1.0f, 0.0f));
					else if (i % 4 == 3)
						sommets[i] = CSommetBloc(XMFLOAT3(buffer[0], buffer[2], buffer[1])
							, XMFLOAT3(buffer[3], buffer[5], buffer[4]), XMFLOAT2(1.0f, 1.0f));

					CSommetBloc sommet = sommets[i];
					i++;
				}
				state = (state + 1) % 6;
			}
			else {
				s += c;
			}
		}

		i = 0;
		s = "";
		state = 0;
		int bufferIndex[3];
		getline(MyReadFile, input);
		for (auto c : input) {
			if (c == ';') {
				int n = stoi(s);
				bufferIndex[state] = n;
				if (state == 2) {
					index_bloc[i++] = static_cast<uint32_t>(bufferIndex[0]);
					index_bloc[i++] = static_cast<uint32_t>(bufferIndex[1]);
					index_bloc[i++] = static_cast<uint32_t>(bufferIndex[2]);
				}
				s = "";
				state = (state + 1) % 3;
			}
			else {
				s += c;
			}
		}
	}

	void CTerrain::ReadMesh2() {
		ifstream file("output5.bin", ios::binary);

		if (!file) {
			cerr << "Erreur lors de l'ouverture du fichier." << endl;
			return;
		}

		// ========== Lire les données ==========
		unsigned int nbSommets;
		file.read(reinterpret_cast<char*>(&nbSommets), sizeof(nbSommets));
		nSommets = nbSommets;
		M = sqrt(nbSommets) + 1;

		sommets = new CSommetBloc[nSommets];

		for (unsigned int i = 0; i < nbSommets; ++i) {
			XMFLOAT3 pos, normale;
			XMFLOAT2 coordTex;
			file.read(reinterpret_cast<char*>(&pos), sizeof(pos));
			file.read(reinterpret_cast<char*>(&normale), sizeof(normale));
			sommets[i].SetPositionFromBin(pos);
			sommets[i].SetNormalFromBin(normale);
			if (i / M == 1)
				int oooo = 22;
			coordTex = XMFLOAT2(i / (M-1), i % (M-1));
			sommets[i].SetCoordTex(coordTex);

		}

		unsigned int nbPolygones;
		file.read(reinterpret_cast<char*>(&nbPolygones), sizeof(nbPolygones));
		nPolygones = nbPolygones;

		index_bloc = new uint32_t[3 * nPolygones];

		file.read(reinterpret_cast<char*>(index_bloc), nbPolygones * 3 * sizeof(unsigned int));

		file.close();

	}

	// FONCTION : CTerrain, constructeur paramétré
	// BUT : Constructeur d’une classe de bloc
	// PARAMÈTRES:
	// dx, dy, dz:dimension en x, y, et z
	// pDispositif: pointeur sur notre objet dispositif
	CTerrain::CTerrain(CDispositifD3D11* pDispositif_)
		: pDispositif(pDispositif_) // Prendre en note le dispositif
	{

		ReadMesh2();

		pTextureD3D = 0;
		pSampleState = 0;
		// Création du vertex buffer et copie des sommets
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(CSommetBloc) * nSommets;			//=================
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;
		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = sommets;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pVertexBuffer),
			DXE_CREATIONVERTEXBUFFER);
		// Création de l’index buffer et copie des indices
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = 3 * nPolygones * sizeof(uint32_t);		//=================
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_bloc;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pIndexBuffer),
			DXE_CREATIONINDEXBUFFER);
		InitEffet();

		matWorld = XMMatrixIdentity();
		rotation = 0.0f;

	}
	void CTerrain::InitEffet()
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

		DXEssayer(D3DCompileFromFile(L"MiniPhong2.fx", 0, 0, 0,
			"fx_5_0", 0, 0,
			&pFXBlob, 0),
			DXE_ERREURCREATION_FX);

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
		DXEssayer(pD3DDevice->CreateInputLayout(CSommetBloc::layout,
			CSommetBloc::numElements,
			vsCodePtr,
			vsCodeLen,
			&pVertexLayout),
			DXE_CREATIONLAYOUT);

		// Initialisation des paramètres de sampling de la texture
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

	void CTerrain::Anime(float tempsEcoule)
	{
		float const maxIJ = 1081.0;
		float const scaleIJ = 0.01;
		float const scaleXYZ = 2.5;

		//rotation = rotation + ((XM_PI * 0.5f) / 3.0f * tempsEcoule);

		matWorld = XMMatrixRotationY(rotation);
		matWorld = XMMatrixMultiply(XMMatrixTranslation(-maxIJ*scaleIJ*scaleXYZ/2, -3.0, -maxIJ * scaleIJ * scaleXYZ / 2), matWorld);
		matWorld = XMMatrixMultiply(XMMatrixScaling(scaleXYZ, 2*scaleXYZ, scaleXYZ), matWorld);
		

	}
	void CTerrain::Draw()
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
		pImmediateContext->IASetIndexBuffer(pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);

		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout);

		// Activer le VS
		//pImmediateContext->VSSetShader(pVertexShader, nullptr, 0);
 
		// Initialiser et sélectionner les « constantes » du VS
		ShadersParams sp;
		XMMATRIX viewProj;

		// On récupère la bonne MatViewProj en fonction de caméra actuel du moteur
		if (CMoteurWindows::GetInstance().GetTypeCurrentCamera() == FREE)
			viewProj = CMoteurWindows::GetInstance().GetFreeCamera().GetMatViewProj();
		else
			viewProj = CMoteurWindows::GetInstance().GetLevelCamera().GetMatViewProj();
			
		sp.matWorldViewProj = XMMatrixTranspose(matWorld * viewProj);
		sp.matWorld = XMMatrixTranspose(matWorld);
		sp.vLumiere = XMVectorSet(-10.0f, 10.0f, -10.0f, 1.0f);
		sp.vCamera = XMVectorSet(0.0f, 0.0f, -10.0f, 1.0f);
		sp.vAEcl = XMVectorSet(0.1f, 0.1f, 0.1f, 1.0f);
		sp.vAMat = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vDEcl = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vDMat = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vSEcl = XMVectorSet(0.5f, 0.5f, 0.5f, 1.0f);
		sp.vSMat = XMVectorSet(0.5f, 0.5f, 0.5f, 1.0f);
		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0,
			0);
		// Nous n’avons qu’un seul CBuffer
		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer);

		// Activation de la texture
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		variableTexture->SetResource(pTextureD3D);
		// Activation de la texture
		ID3DX11EffectShaderResourceVariable* variableTexture_2;
		variableTexture = pEffet->GetVariableByName("textureEntree_2")->AsShaderResource();
		variableTexture->SetResource(pTextureD3D_2);
		// Activation de la texture
		ID3DX11EffectShaderResourceVariable* variableTexture_3;
		variableTexture = pEffet->GetVariableByName("textureEntree_3")->AsShaderResource();
		variableTexture->SetResource(pTextureD3D_3);
		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);
		// **** Rendu de l’objet
		pPasse->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(nPolygones * sizeof(uint32_t), 0, 0);
	}
	CTerrain::~CTerrain()
	{
		//DXRelacher(pPixelShader);
		DXRelacher(pConstantBuffer);
		DXRelacher(pVertexLayout);
		//DXRelacher(pVertexShader);
		DXRelacher(pIndexBuffer);
		DXRelacher(pVertexBuffer);
	}

	void CTerrain::InitShaders()
	{
		// Compilation et chargement du vertex shader
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		ID3DBlob* pVSBlob = nullptr;
		DXEssayer(D3DCompileFromFile(L"MiniPhong.vhl",
			nullptr, nullptr,
			"MiniPhongVS",
			"vs_5_0",
			D3DCOMPILE_ENABLE_STRICTNESS,
			0,
			&pVSBlob, nullptr), DXE_FICHIER_VS);
		DXEssayer(pD3DDevice->CreateVertexShader(pVSBlob->GetBufferPointer(),
			pVSBlob->GetBufferSize(),
			nullptr,
			&pVertexShader),
			DXE_CREATION_VS);
		// Créer l’organisation des sommets
		pVertexLayout = nullptr;
		DXEssayer(pD3DDevice->CreateInputLayout(CSommetBloc::layout,
			CSommetBloc::numElements,
			pVSBlob->GetBufferPointer(),
			pVSBlob->GetBufferSize(),
			&pVertexLayout),
			DXE_CREATIONLAYOUT);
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
			nullptr, nullptr,
			"MiniPhongPS",
			"ps_5_0",
			D3DCOMPILE_ENABLE_STRICTNESS,
			0,
			&pPSBlob,
			nullptr), DXE_FICHIER_PS);
		DXEssayer(pD3DDevice->CreatePixelShader(pPSBlob->GetBufferPointer(),
			pPSBlob->GetBufferSize(),
			nullptr,
			&pPixelShader),
			DXE_CREATION_PS);
		pPSBlob->Release(); // On n’a plus besoin du blob
	}
	void CTerrain::SetTexture(CTexture* pTexture, CTexture* pTexture_2, CTexture* pTexture_3)
	{
		pTextureD3D = pTexture->GetD3DTexture();
		pTextureD3D_2 = pTexture_2->GetD3DTexture();
		pTextureD3D_3 = pTexture_3->GetD3DTexture();
	}
}