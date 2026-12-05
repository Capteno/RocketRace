#pragma once
#include "Effects/Shader.h"
#include "Utils/Singleton.h"

#include <map>
#include <string>

namespace RocketRace
{
	class ShaderManager : public Singleton<ShaderManager>
	{
	private:
		std::map<std::string, Shader> shaders;

	public:
		Shader& GetShader(const std::string& name) {
			return shaders.try_emplace(name, name).first->second;
		}
	};
} // namespace RocketRace
