#include "stdafx.h"
#include "Effet/Shader.h"

#include "Core/MoteurWindows.h"
#include "Utils/DXCreate.h"
#include "Utils/util.h"

#include <string>

namespace PM3D
{
	Shader::Shader(const std::string& name) : name(name)
	{
		ID3D11Device* pD3DDevice = MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice();

		const std::wstring shaderPath = DossierExe() / L"Shaders" / (std::wstring(name.begin(), name.end()) + L".cso");

		pEffet = DXCreate::Effect(pD3DDevice, shaderPath, DXE_ERREURCREATION_FX);
		pTechnique = pEffet->GetTechniqueByIndex(0);
		pPasse = pTechnique->GetPassByIndex(0);
	}
} // namespace PM3D
