#pragma once
#include "MeshObject/Mesh.h"
#include "Resources/OBJLoader.h"
#include "Utils/Singleton.h"

#include <concepts>
#include <unordered_map>

namespace RocketRace
{
	class MeshManager : public Singleton<MeshManager>
	{
	private:
		std::unordered_map<std::string, Mesh> meshes;   // les références restent valides même quand la table s'agrandit

	public:
		const Mesh& Get(const ILoader& loader) {
			return meshes.try_emplace(loader.GetSourcePath(), loader).first->second;   // construit seulement si absent
		}
		// Lit l'OBJ seulement s'il n'est pas déjà en cache (même clé que OBJLoader::GetSourcePath)
		const Mesh& Get(const std::string& file, const std::string& dir) {
			return Get(dir + file, [&] { OBJLoader loader; loader.Load(LoadParams{ file, dir }); return Mesh(loader); });
		}
		template <std::invocable Factory>
		const Mesh& Get(const std::string& name, Factory&& make) {
			auto it = meshes.find(name);
			if (it == meshes.end()) it = meshes.emplace(name, make()).first;
			return it->second;
		}

		size_t Count() const noexcept { return meshes.size(); }
	};
}