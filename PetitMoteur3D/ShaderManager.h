#pragma once
#include <map>
#include <string>
#include "Shader.h"

class ShaderManager
{
private:
	ShaderManager() = default;
	~ShaderManager() {
		for (auto& shader : shaders) {
			delete shader.second;
		}
	}

	ShaderManager(const ShaderManager&) = delete;
	ShaderManager& operator=(const ShaderManager&) = delete;

	std::map<std::string, Shader*> shaders;

public:
	static ShaderManager& GetInstance() {
		static ShaderManager instance;
		return instance;
	}


	Shader* GetShader(const std::string& name) {
		if (shaders.find(name) == shaders.end())
			shaders[name] = new Shader(name);

		return shaders[name];
	}
};