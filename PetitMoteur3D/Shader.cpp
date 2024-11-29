#include "stdafx.h"
#include "MoteurWindows.h"
#include "Shader.h"


Shader::Shader(const std::string& name) : name(name)
{
	ID3D11Device* pD3DDevice = MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice();

	ID3DBlob* pFXBlob = nullptr;

	std::wstring shaderPath = L"Shaders/" + std::wstring(name.begin(), name.end()) + L".fx";

	DXEssayer(D3DCompileFromFile(shaderPath.c_str(), 0, 0, 0, "fx_5_0", 0, 0, &pFXBlob, 0), DXE_ERREURCREATION_FX);
	D3DX11CreateEffectFromMemory(pFXBlob->GetBufferPointer(), pFXBlob->GetBufferSize(), 0, pD3DDevice, &pEffet);
	pFXBlob->Release();
	pTechnique = pEffet->GetTechniqueByIndex(0);
	pPasse = pTechnique->GetPassByIndex(0);
}