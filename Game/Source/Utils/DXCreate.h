#pragma once

#include "Utils/DXError.h"

#include <d3dx11effect.h>
#include <DDSTextureLoader11.h>

#include <wrl/client.h>

#include <source_location>
#include <string>

namespace RocketRace
{
	using Microsoft::WRL::ComPtr;

	// Création des objets DirectX / COM : chaque fonction renvoie l'objet créé (jamais nul) ou lance DXError.
	// Pas de paramètre de sortie chez l'appelant, donc l'analyse de code n'a pas à deviner si la création a réussi.
	namespace DXCreate
	{
		namespace detail
		{
			template <class T, class Call>
			ComPtr<T> Create(Call&& call, int code, const std::source_location& location)
			{
				ComPtr<T> object;
				ThrowIfFailed(call(object.GetAddressOf()), code, location);
				return object;
			}
		}

		// ================================ Ressources et états D3D11 ================================ //

		inline ComPtr<ID3D11Buffer> Buffer(ID3D11Device* device, const D3D11_BUFFER_DESC& desc, const D3D11_SUBRESOURCE_DATA* initialData,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11Buffer>([&](ID3D11Buffer** pp) { return device->CreateBuffer(&desc, initialData, pp); }, code, location);
		}

		template <class T>
		inline ComPtr<ID3D11Buffer> CreateConstantBuffer(ID3D11Device* device)
		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = sizeof(T),
				.Usage = D3D11_USAGE_DEFAULT,
				.BindFlags = D3D11_BIND_CONSTANT_BUFFER,
				.CPUAccessFlags = 0,
			};

			return DXCreate::Buffer(device, bd, nullptr, 0);
		}

		inline ComPtr<ID3D11InputLayout> InputLayout(ID3D11Device* device, const D3D11_INPUT_ELEMENT_DESC* elements, UINT elementCount,
			const void* shaderBytecode, SIZE_T bytecodeLength, int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11InputLayout>([&](ID3D11InputLayout** pp) { return device->CreateInputLayout(elements, elementCount, shaderBytecode, bytecodeLength, pp); }, code, location);
		}

		inline ComPtr<ID3D11Texture2D> Texture2D(ID3D11Device* device, const D3D11_TEXTURE2D_DESC& desc, const D3D11_SUBRESOURCE_DATA* initialData,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11Texture2D>([&](ID3D11Texture2D** pp) { return device->CreateTexture2D(&desc, initialData, pp); }, code, location);
		}

		inline ComPtr<ID3D11RenderTargetView> RenderTargetView(ID3D11Device* device, ID3D11Resource* resource, const D3D11_RENDER_TARGET_VIEW_DESC* desc,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11RenderTargetView>([&](ID3D11RenderTargetView** pp) { return device->CreateRenderTargetView(resource, desc, pp); }, code, location);
		}

		inline ComPtr<ID3D11ShaderResourceView> ShaderResourceView(ID3D11Device* device, ID3D11Resource* resource, const D3D11_SHADER_RESOURCE_VIEW_DESC* desc,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11ShaderResourceView>([&](ID3D11ShaderResourceView** pp) { return device->CreateShaderResourceView(resource, desc, pp); }, code, location);
		}

		// Détache la texture du shader avant de réutiliser la ressource comme cible de rendu (shadow map, post-process).
		// Même effet que SetResource(nullptr), mais l'annotation SAL de SetResource refuse nullptr alors que celle de SetResourceArray l'accepte.
		inline void DetachTexture(ID3DX11EffectShaderResourceVariable* variable)
		{
			ID3D11ShaderResourceView* none = nullptr;
			variable->SetResourceArray(&none, 0, 1);
		}

		inline ComPtr<ID3D11DepthStencilView> DepthStencilView(ID3D11Device* device, ID3D11Resource* resource, const D3D11_DEPTH_STENCIL_VIEW_DESC* desc,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11DepthStencilView>([&](ID3D11DepthStencilView** pp) { return device->CreateDepthStencilView(resource, desc, pp); }, code, location);
		}

		inline ComPtr<ID3D11BlendState> BlendState(ID3D11Device* device, const D3D11_BLEND_DESC& desc,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11BlendState>([&](ID3D11BlendState** pp) { return device->CreateBlendState(&desc, pp); }, code, location);
		}

		inline ComPtr<ID3D11DepthStencilState> DepthStencilState(ID3D11Device* device, const D3D11_DEPTH_STENCIL_DESC& desc,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11DepthStencilState>([&](ID3D11DepthStencilState** pp) { return device->CreateDepthStencilState(&desc, pp); }, code, location);
		}

		inline ComPtr<ID3D11RasterizerState> RasterizerState(ID3D11Device* device, const D3D11_RASTERIZER_DESC& desc,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11RasterizerState>([&](ID3D11RasterizerState** pp) { return device->CreateRasterizerState(&desc, pp); }, code, location);
		}

		inline ComPtr<ID3D11SamplerState> SamplerState(ID3D11Device* device, const D3D11_SAMPLER_DESC& desc,
			int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11SamplerState>([&](ID3D11SamplerState** pp) { return device->CreateSamplerState(&desc, pp); }, code, location);
		}

		// ================================ DXGI / swap chain ================================ //

		// Plusieurs objets créés par le même appel
		struct DeviceAndSwapChain
		{
			ComPtr<ID3D11Device> device;
			ComPtr<ID3D11DeviceContext> context;
			ComPtr<IDXGISwapChain> swapChain;
		};

		inline DeviceAndSwapChain DeviceWithSwapChain(UINT flags, const D3D_FEATURE_LEVEL* featureLevels, UINT featureLevelCount, const DXGI_SWAP_CHAIN_DESC& desc,
			int code, std::source_location location = std::source_location::current())
		{
			DeviceAndSwapChain result;
			ThrowIfFailed(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, featureLevels, featureLevelCount, D3D11_SDK_VERSION,
				&desc, result.swapChain.GetAddressOf(), result.device.GetAddressOf(), nullptr, result.context.GetAddressOf()), code, location);
			return result;
		}

		inline ComPtr<ID3D11Texture2D> BackBuffer(IDXGISwapChain* swapChain, int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11Texture2D>([&](ID3D11Texture2D** pp) { return swapChain->GetBuffer(0, IID_PPV_ARGS(pp)); }, code, location);
		}

		inline ComPtr<IDXGIFactory> DXGIFactory(int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<IDXGIFactory>([](IDXGIFactory** pp) { return CreateDXGIFactory(IID_PPV_ARGS(pp)); }, code, location);
		}

		inline ComPtr<IDXGIOutput> Output(IDXGIAdapter* adapter, UINT index, int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<IDXGIOutput>([&](IDXGIOutput** pp) { return adapter->EnumOutputs(index, pp); }, code, location);
		}

		// ================================ Fichiers ================================ //

		inline ComPtr<ID3DX11Effect> Effect(ID3D11Device* device, const std::wstring& file, int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3DX11Effect>([&](ID3DX11Effect** pp) { return D3DX11CreateEffectFromFile(file.c_str(), 0, device, pp); }, code, location);
		}

		inline ComPtr<ID3D11ShaderResourceView> DDSTexture(ID3D11Device* device, const std::wstring& file, int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11ShaderResourceView>([&](ID3D11ShaderResourceView** pp) { return DirectX::CreateDDSTextureFromFile(device, file.c_str(), nullptr, pp); }, code, location);
		}

		inline ComPtr<ID3D11ShaderResourceView> DDSTextureCube(ID3D11Device* device, const std::wstring& file, int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<ID3D11ShaderResourceView>([&](ID3D11ShaderResourceView** pp) {
				return DirectX::CreateDDSTextureFromFileEx(device, file.c_str(), 0, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE, 0,
					D3D11_RESOURCE_MISC_TEXTURECUBE, DirectX::DDS_LOADER_DEFAULT, nullptr, pp);
			}, code, location);
		}

		// Texture 2D derrière une vue (pour lire ses dimensions)
		inline ComPtr<ID3D11Texture2D> TextureFromView(ID3D11ShaderResourceView* view, int code, std::source_location location = std::source_location::current())
		{
			ComPtr<ID3D11Resource> resource;
			view->GetResource(resource.GetAddressOf());
			return detail::Create<ID3D11Texture2D>([&](ID3D11Texture2D** pp) { return resource->QueryInterface(IID_PPV_ARGS(pp)); }, code, location);
		}

		// ================================ DirectInput ================================ //

		inline ComPtr<IDirectInput8> DirectInput(HINSTANCE instance, int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<IDirectInput8>([&](IDirectInput8** pp) {
				return DirectInput8Create(instance, DIRECTINPUT_VERSION, IID_IDirectInput8, reinterpret_cast<void**>(pp), nullptr);
			}, code, location);
		}

		inline ComPtr<IDirectInputDevice8> DirectInputDevice(IDirectInput8* directInput, REFGUID guid, int code, std::source_location location = std::source_location::current())
		{
			return detail::Create<IDirectInputDevice8>([&](IDirectInputDevice8** pp) { return directInput->CreateDevice(guid, pp, nullptr); }, code, location);
		}
	}
} // namespace RocketRace
