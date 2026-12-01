#include "stdafx.h"
#include "Core/MoteurWindows.h"
#include "Effet/Shader.h"

Shader::Shader(const std::string& name) : name(name)
{
	ID3D11Device* pD3DDevice = MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice();

	const std::wstring shaderPath = DossierExe() / L"Shaders" / (std::wstring(name.begin(), name.end()) + L".cso");

	D3DX11CreateEffectFromFile(shaderPath.c_str(), 0, pD3DDevice, &pEffet);
	pTechnique = pEffet->GetTechniqueByIndex(0);
	pPasse = pTechnique->GetPassByIndex(0);
}