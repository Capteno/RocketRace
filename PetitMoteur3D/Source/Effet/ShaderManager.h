#pragma once
#include "Effet/Shader.h"

#include <map>
#include <string>

namespace PM3D
{
	class ShaderManager
	{
	private:
		ShaderManager() noexcept = default;
		~ShaderManager() = default;

		ShaderManager(const ShaderManager&) = delete;
		ShaderManager& operator=(const ShaderManager&) = delete;

		std::map<std::string, Shader> shaders;

	public:
		static ShaderManager& GetInstance() noexcept {
			static ShaderManager instance;
			return instance;
		}

		Shader& GetShader(const std::string& name) {
			return shaders.try_emplace(name, name).first->second;
		}
	};
} // namespace PM3D
