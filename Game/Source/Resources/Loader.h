#pragma once

#include <string>
#include <vector>

namespace RocketRace
{
	class LoadParams {
	public:
		LoadParams() noexcept
		{
			bInvertCulling = true;
			bLeftHanded = false;
		}

		LoadParams(std::string _FileName, std::string _PathName)
			: FileName(_FileName), PathName(_PathName)
		{
			bInvertCulling = true;
			bLeftHanded = false;
		}

		LoadParams(std::string _FileName, std::string _PathName, bool _bInvertCulling, bool _bLeftHanded)
			: FileName(_FileName), PathName(_PathName), bInvertCulling(_bInvertCulling), bLeftHanded(_bLeftHanded)
		{
		}

		std::string FileName;
		std::string PathName;
		bool bInvertCulling;
		bool bLeftHanded;
	};
	class ILoader {
	public:
		virtual ~ILoader() = default;
		virtual void Load(const LoadParams& param, bool isPhysX=false) = 0;
		virtual size_t GetVertexCount() const = 0;
		virtual size_t GetIndexCount() const = 0;
		virtual const void* GetIndexData() const = 0;
		virtual int GetSubsetCount() const = 0;
		virtual size_t GetMaterialCount() const = 0;
		virtual void GetMaterial(int _i,
			std::string& _TextureFileName,
			std::string& _MaterialName,
			DirectX::XMFLOAT4& _Ambient,
			DirectX::XMFLOAT4& _Diffuse,
			DirectX::XMFLOAT4& _Specular,
			float& _Power) const = 0;
		virtual const std::string& GetMaterialName(int i) const = 0;
		virtual void CopySubsetIndex(std::vector<int>& dest) const = 0;
		virtual const DirectX::XMFLOAT3& GetPosition(size_t vertexIndex) const = 0;
		virtual const DirectX::XMFLOAT2& GetTexCoord(size_t vertexIndex) const = 0;
		virtual const DirectX::XMFLOAT3& GetNormal(size_t vertexIndex) const = 0;

		virtual const std::string& GetSourcePath() const = 0;
	};
} // namespace RocketRace 