#include "stdafx.h"
#include "AfficheurParticule.h"
#include "resource.h"
#include "MoteurWindows.h"
#include "util.h"
namespace PM3D
{
	CSommetSprite AfficheurParticule::sommets[6] = {
		CSommetSprite(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		CSommetSprite(XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f)),
		CSommetSprite(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		CSommetSprite(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		CSommetSprite(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		CSommetSprite(XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f))
	};

	AfficheurParticule::AfficheurParticule()
	{
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();
		unsigned long* indices;
		int i;
		D3D11_BUFFER_DESC vertexBufferDesc, indexBufferDesc;
		D3D11_SUBRESOURCE_DATA vertexData, indexData;
		HRESULT result;


		m_vertices = 0;
		m_vertexBuffer = 0;
		m_indexBuffer = 0;
		// Set the maximum number of vertices in the vertex array.
		m_vertexCount = MAX_PARTICLES * 6;
		// Set the maximum number of indices in the index array.
		m_indexCount = m_vertexCount;
		// Create the vertex array for the particles that will be rendered.
		m_vertices = new VertexType[m_vertexCount];
		// Create the index array.
		indices = new unsigned long[m_indexCount];
		// Initialize vertex array to zeros at first.
		memset(m_vertices, 0, (sizeof(VertexType) * m_vertexCount));

		// Initialize the index array.
		for (i = 0; i < m_indexCount; i++)
		{
			indices[i] = i;
		}
		// Set up the description of the dynamic vertex buffer.
		vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
		vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		vertexBufferDesc.MiscFlags = 0;
		vertexBufferDesc.StructureByteStride = 0;

		// Give the subresource structure a pointer to the vertex data.
		vertexData.pSysMem = m_vertices;
		vertexData.SysMemPitch = 0;
		vertexData.SysMemSlicePitch = 0;

		// Now finally create the vertex buffer.
		//result = device->CreateBuffer(&vertexBufferDesc, &vertexData, &m_vertexBuffer);
		// Set up the description of the static index buffer.
		indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
		indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
		indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
		indexBufferDesc.CPUAccessFlags = 0;
		indexBufferDesc.MiscFlags = 0;
		indexBufferDesc.StructureByteStride = 0;

		//// Give the subresource structure a pointer to the index data.
		indexData.pSysMem = indices;
		indexData.SysMemPitch = 0;
		indexData.SysMemSlicePitch = 0;

		//// Create the index buffer.
		//result = device->CreateBuffer(&indexBufferDesc, &indexData, &m_indexBuffer);

		//// Release just the index array since it is no longer needed.
		delete[] indices;
		indices = 0;
		DXEssayer(pD3DDevice->CreateBuffer(&vertexBufferDesc, &vertexData, &m_vertexBuffer),
			DXE_CREATIONVERTEXBUFFER);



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
	void AfficheurParticule::InitEffet()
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
		pEffet = ShaderManager::GetInstance().GetShader("Sprite1")->GetEffet();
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

	AfficheurParticule::~AfficheurParticule()
	{
		DXRelacher(pConstantBuffer);
		DXRelacher(pSampleState);
		DXRelacher(pVertexLayout);
		DXRelacher(pVertexBuffer);
	}

	void AfficheurParticule::UpdateBuffers(ParticleType* m_particleList, int m_currentParticleCount, float m_particleSize) {

		int index, i;
		HRESULT result;
		D3D11_MAPPED_SUBRESOURCE mappedResource;
		VertexType* verticesPtr;


		// Initialize vertex array to zeros at first.
		memset(m_vertices, 0, (sizeof(VertexType) * m_vertexCount));

		// Now build the vertex array from the particle list array.  Each particle is a quad made out of two triangles.
		index = 0;

		for (i = 0; i < m_currentParticleCount; i++)
		{
			// Bottom left.
			m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX - m_particleSize, m_particleList[i].positionY - m_particleSize, m_particleList[i].positionZ);
			m_vertices[index].texture = XMFLOAT2(0.0f, 1.0f);
			m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
			index++;

			// Top left.
			m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX - m_particleSize, m_particleList[i].positionY + m_particleSize, m_particleList[i].positionZ);
			m_vertices[index].texture = XMFLOAT2(0.0f, 0.0f);
			m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
			index++;

			// Bottom right.
			m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX + m_particleSize, m_particleList[i].positionY - m_particleSize, m_particleList[i].positionZ);
			m_vertices[index].texture = XMFLOAT2(1.0f, 1.0f);
			m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
			index++;

			// Bottom right.
			m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX + m_particleSize, m_particleList[i].positionY - m_particleSize, m_particleList[i].positionZ);
			m_vertices[index].texture = XMFLOAT2(1.0f, 1.0f);
			m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
			index++;

			// Top left.
			m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX - m_particleSize, m_particleList[i].positionY + m_particleSize, m_particleList[i].positionZ);
			m_vertices[index].texture = XMFLOAT2(0.0f, 0.0f);
			m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
			index++;

			// Top right.
			m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX + m_particleSize, m_particleList[i].positionY + m_particleSize, m_particleList[i].positionZ);
			m_vertices[index].texture = XMFLOAT2(1.0f, 0.0f);
			m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
			index++;
		}

		// Lock the vertex buffer.
		result = pDispositif->GetImmediateContext()->Map(m_vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

		// Get a pointer to the data in the vertex buffer.
		verticesPtr = (VertexType*)mappedResource.pData;

		// Copy the data into the vertex buffer.
		memcpy(verticesPtr, (void*)m_vertices, (sizeof(VertexType) * m_vertexCount));

		// Unlock the vertex buffer.
		pDispositif->GetImmediateContext()->Unmap(m_vertexBuffer, 0);



	}

	void AfficheurParticule::Draw()
	{
		unsigned int stride;
		unsigned int offset;


		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext =
			pDispositif->GetImmediateContext();
		// Set vertex buffer stride and offset.
		stride = sizeof(VertexType);
		offset = 0;

		// Set the vertex buffer to active in the input assembler so it can be rendered.
		pImmediateContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);

		// Set the index buffer to active in the input assembler so it can be rendered.
		pImmediateContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);

		// Set the type of primitive that should be rendered from this vertex buffer.
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout);
		ShadersParams sp; 
		//sp.matWVP = XMMatrixTranspose(tabSprites[i].first->matPosDim/* * rotation*/ * viewProj);
		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr,
			&sp, 0, 0);
		ID3DX11EffectConstantBuffer* pCB =
			pEffet->GetConstantBufferByName("param");
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture =
			pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		pCB->SetConstantBuffer(pConstantBuffer);
		// Activation de la texture
		pPasse->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(m_indexCount, 0, 0);
		//return;
		
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(
			D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// Source des sommets
		stride = sizeof(CSommetSprite);
		offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride,
			&offset);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout);
		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);
		/*ID3DX11EffectConstantBuffer**/ pCB =
			pEffet->GetConstantBufferByName("param");
		/*ID3DX11EffectShaderResourceVariable**/ variableTexture;
		variableTexture =
			pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		const XMMATRIX& viewProj =
			CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
		pDispositif->ActiverMelangeAlpha();
		pDispositif->DesactiverDepthBuffer();
		// Faire le rendu de tous nos sprites
		for (int i = 0; i < tabSprites.size(); ++i)
		{
			if (tabSprites[i].second) {//On regarde si le sprite doit être affiché
				// Initialiser et sélectionner les « constantes » de l’effet
				ShadersParams sp;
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

	int AfficheurParticule::AjouterPanneau(const std::string& NomTexture,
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
		pPanneau->position = XMVectorSet(_position.x, _position.y, _position.z, 1);
		pPanneau->matScaling = XMMatrixScaling(pPanneau->dimension.x,
			pPanneau->dimension.y, 1.0f);
		pPanneau->matTranslation = XMMatrixTranslation(_position.x, _position.y, _position.z);
		pPanneau->matPosDim = XMMatrixScaling(pPanneau->dimension.x,
			pPanneau->dimension.y, 1.0f) *
			XMMatrixTranslation(_position.x, _position.y, _position.z);
		// On l’ajoute à notre vecteur
		int n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pPanneau), true });
		return n;
	}
	
}