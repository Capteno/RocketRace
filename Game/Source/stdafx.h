// stdafx.h : fichier Include pour les fichiers Include système standard,
// ou les fichiers Include spécifiques aux projets qui sont utilisés fréquemment,
// et sont rarement modifiés
//

#pragma once

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN		// Exclure les en-têtes Windows rarement utilisés
// Fichiers d'en-tête Windows :
#include <windows.h>

// Fichiers d'en-tête C RunTime
#include <cassert>
#include <cstdint>
#include <tchar.h>

// Fichiers d'en-tête C++ RunTime
#include <exception>

// TODO : faites référence ici aux en-têtes supplémentaires nécessaires au programme
#define _XM_NO_INTRINSICS_ 
#include <d3d11.h> 
#include <DirectXMath.h> 

#include <d3dcompiler.h>
#define DIRECTINPUT_VERSION 0x0800	// DirectInput 8 ; evite le message par defaut de dinput.h
#include <dinput.h>

// ImGui
#define IMGUI_DEFINE_MATH_OPERATORS
#include <ImGui/imgui.h>
#include <ImGui/imgui_impl_dx11.h>
#include <ImGui/imgui_impl_win32.h>

// Bibliothèques externes lourdes et stables : précompilées une seule fois (chaque fichier garde ses propres #include)
#include <PxPhysicsAPI.h>
#include <d3dx11effect.h>
#include <wrl/client.h>

// Bibliothèque standard la plus utilisée
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>