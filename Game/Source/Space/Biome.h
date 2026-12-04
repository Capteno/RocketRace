#pragma once
#include "GameObject/DirectXMeshObject.h"
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/TypeObject.h"
#include "Light/TypeLight.h"
#include "Resources/OBJLoader.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <string>
#include <vector>

namespace RocketRace
{
	class Biome
	{
	private:
		static float time;

	protected:
		std::vector<std::unique_ptr<PhysXStaticObject>> invTriggers;                // Triggers invisibles
		std::vector<std::unique_ptr<StaticMeshObject>>  visTriggers;                // Triggers visibles
		std::vector<std::unique_ptr<StaticMeshObject>>  visTriggersToDelete;        // Triggers visibles ramassés, détruits après la simulation PhysX
		std::vector<std::unique_ptr<DynamicMeshObject>> animals;
		std::vector<std::unique_ptr<DirectXMeshObject>> backSets;                   // Décors arrières
		std::vector<std::pair<std::unique_ptr<StaticMeshObject>, std::pair<int, int>>> colliders;  // Obstacles + tours (premier, dernier) où ils sont actifs

		unsigned int nbMysterieBoxTaken = 0;

	public:
		Biome() = default;
		~Biome() = default;

		// Getters
		const std::vector<std::unique_ptr<PhysXStaticObject>>&  GetInvTriggers() const noexcept { return invTriggers; }
		const std::vector<std::unique_ptr<StaticMeshObject>>&   GetVisTriggers() const noexcept { return visTriggers; }
		std::vector<std::unique_ptr<StaticMeshObject>>&         GetVisTriggersToDelete() noexcept { return visTriggersToDelete; }
		const std::vector<std::unique_ptr<DynamicMeshObject>>&  GetAnimals()     const noexcept { return animals; }
		const std::vector<std::unique_ptr<DirectXMeshObject>>&  GetBackSets()    const noexcept { return backSets; }
		const std::vector<std::pair<std::unique_ptr<StaticMeshObject>, std::pair<int, int>>>& GetColliders() const noexcept { return colliders; }

		virtual void Init() = 0;
		virtual void ReplaceAnimals() = 0;
		virtual void ReplaceBonusMalus() = 0;

		void EraseAllBoostsMysteries();
		void EraseAllMysteries();
		void EraseAllBoosts();

		void InitBoosts(std::string filePath, STypeObject::Enum typeObject, bool isInBiomeA);
		void InitMysteriesBox(std::string filePath, bool isInBiomeA);
		void AddMysteriesBox(std::string filePath, bool isInBiomeA);
		void MysterieBoxTaken() noexcept { nbMysterieBoxTaken++; }

		void SimulateGravity();

		void RemoveAllActorsFromPhysXScene();
		void AddDynamicsActorsToPhysXScene();

		void UpdateStaticActorsFromPhysXScene();
		void RemoveStaticActorsFromPhysXScene();
		void AddStaticActorsToPhysXScene();

		void Update();

		void Draw();
		void DrawShadowMap(STypeLight::Enum typeLight);

		void CreateVisTrigger(physx::PxQuat quat, OBJLoader& loader, bool isinBiomeA, STypeObject::Enum typeObject);
		void RemoveVisTrigger(void* userdata);
		bool IsQuatFree(physx::PxQuat quat);

		void Cleanup() noexcept;
	};
} // namespace RocketRace
