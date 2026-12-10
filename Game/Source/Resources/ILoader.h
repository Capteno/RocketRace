#pragma once

#include "Resources/LoadParams.h"

#include <string>
#include <vector>

namespace RocketRace
{
	class ILoader {
	public:
		virtual ~ILoader() = default;
		virtual void Load(const LoadParams& param, bool isPhysX=false) = 0;
		virtual size_t GetVertexCount() const = 0;
		virtual size_t GetIndexCount() const = 0;
		virtual const void* GetIndexData() const = 0;
		virtual int GetSubsetCount() const = 0;
		virtual size_t GetMaterialCount() const = 0;
		virtual void GetMaterial(int index,
			std::string& outTextureFileName,
			std::string& outMaterialName,
			DirectX::XMFLOAT4& outAmbient,
			DirectX::XMFLOAT4& outDiffuse,
			DirectX::XMFLOAT4& outSpecular,
			float& outPower) const = 0;
		virtual const std::string& GetMaterialName(int i) const = 0;
		virtual void CopySubsetIndex(std::vector<int>& dest) const = 0;
		virtual const DirectX::XMFLOAT3& GetPosition(size_t vertexIndex) const = 0;
		virtual const DirectX::XMFLOAT2& GetTexCoord(size_t vertexIndex) const = 0;
		virtual const DirectX::XMFLOAT3& GetNormal(size_t vertexIndex) const = 0;

		virtual const std::string& GetSourcePath() const = 0;
	};
} // namespace RocketRace 