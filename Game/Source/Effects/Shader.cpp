#include "stdafx.h"
#include "Effects/Shader.h"

#include "Core/WindowsEngine.h"
#include "Utils/DXCreate.h"
#include "Utils/util.h"

#include <string>

namespace RocketRace
{
	Shader::Shader(const std::string& name) : name(name)
	{
		ID3D11Device* pD3DDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		const std::wstring shaderPath = ExeDir() / L"Shaders" / (std::wstring(name.begin(), name.end()) + L".cso");

		pEffect = DXCreate::Effect(pD3DDevice, shaderPath, DXE_ERRORCREATION_FX);
		pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);
	}
} // namespace RocketRace
