#include "stdafx.h"
#include "Render/QuadRenderer.h"

#include "Core/WindowsEngine.h"
#include "Effects/ShaderManager.h"
#include "resource.h"
#include "UI/SpriteVertex.h"

using namespace DirectX;

namespace RocketRace
{
	namespace
	{
		const SpriteVertex QUAD_VERTICES[] = {
			SpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
			SpriteVertex(XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f)),
			SpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
			SpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
			SpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
			SpriteVertex(XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f))
		};
	}

	QuadRenderer::QuadRenderer(const std::string& shaderName) :
		device(WindowsEngine::GetInstance().GetDevice())
	{
		D3D11_BUFFER_DESC bd{};
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(QUAD_VERTICES);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

		D3D11_SUBRESOURCE_DATA initData{};
		initData.pSysMem = QUAD_VERTICES;

		vertexBuffer = DXCreate::Buffer(device->GetD3DDevice(), bd, &initData, DXE_CREATIONVERTEXBUFFER);

		auto& shader = ShaderManager::GetInstance().GetShader<SpriteVertex>(shaderName);
		effect = shader.GetEffect();
		vertexLayout = shader.GetInputLayout();
		technique = effect->GetTechniqueByIndex(0);
		pass = technique->GetPassByIndex(0);
		paramsVariable = effect->GetConstantBufferByName("Params");
		textureVariable = effect->GetVariableByName("sourceTexture")->AsShaderResource();
		samplerVariable = effect->GetVariableByName("anisotropicWrap")->AsSampler();
	}

	void QuadRenderer::BeginDraw(ID3D11DeviceContext* context) const
	{
		constexpr UINT stride = sizeof(SpriteVertex);
		constexpr UINT offset = 0;
		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		context->IASetVertexBuffers(0, 1, vertexBuffer.GetAddressOf(), &stride, &offset);
		context->IASetInputLayout(vertexLayout);
		samplerVariable->SetSampler(0, device->GetSamplerState());
	}

	void QuadRenderer::DrawQuad(ID3D11DeviceContext* context) const
	{
		context->Draw(static_cast<UINT>(std::size(QUAD_VERTICES)), 0);
	}
} // namespace RocketRace
