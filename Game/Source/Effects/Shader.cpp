#include "stdafx.h"
#include "Effects/Shader.h"

#include "Core/WindowsEngine.h"
#include "Utils/util.h"

namespace RocketRace
{
	void Shader::CreateInputLayout(ID3DX11EffectPass* pILPass, const D3D11_INPUT_ELEMENT_DESC* layout, UINT numElements)
	{
		ID3D11Device* pD3DDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pILPass->GetVertexShaderDesc(&effectVSDesc);

		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex, &effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const uint32_t vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = DXCreate::InputLayout(pD3DDevice, layout, numElements, vsCodePtr, vsCodeLen, DXE_CREATIONLAYOUT);
	}

	Shader::Shader(const std::string& name, const D3D11_INPUT_ELEMENT_DESC* layout, UINT numElements) : name(name)
	{
		ID3D11Device* pD3DDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		const std::wstring shaderPath = ExeDir() / L"Shaders" / (std::wstring(name.begin(), name.end()) + L".cso");

		pEffect = DXCreate::Effect(pD3DDevice, shaderPath, DXE_ERRORCREATION_FX);
		ID3DX11EffectPass* pPass = pEffect->GetTechniqueByIndex(0)->GetPassByIndex(0);

		CreateInputLayout(pPass, layout, numElements);
	}
} // namespace RocketRace
