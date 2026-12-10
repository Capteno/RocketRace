#pragma once
#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "Light/LightId.h"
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
		std::vector<PhysicsBody> invTriggers;                // Triggers invisibles
		std::vector<std::unique_ptr<GameObject>>  visTriggers;                // Triggers visibles
		std::vector<std::unique_ptr<GameObject>>  visTriggersToDelete;        // Triggers visibles ramassés, détruits après la simulation PhysX
		std::vector<std::unique_ptr<GameObject>> animals;
		std::vector<std::unique_ptr<Object3D>> backdrops;                   // Décors arrières
		std::vector<std::pair<std::unique_ptr<GameObject>, std::pair<int, int>>> colliders;  // Obstacles + tours (premier, dernier) où ils sont actifs

		unsigned int takenMysteryBoxCount = 0;

	public:
		Biome() = default;
		~Biome() = default;

		// Getters
		const std::vector<PhysicsBody>&							GetInvTriggers() const noexcept { return invTriggers; }
		const std::vector<std::unique_ptr<GameObject>>&   GetVisTriggers() const noexcept { return visTriggers; }
		std::vector<std::unique_ptr<GameObject>>&         GetVisTriggersToDelete() noexcept { return visTriggersToDelete; }
		const std::vector<std::unique_ptr<GameObject>>&  GetAnimals()     const noexcept { return animals; }
		const std::vector<std::unique_ptr<Object3D>>&			GetBackdrops()    const noexcept { return backdrops; }
		const std::vector<std::pair<std::unique_ptr<GameObject>, std::pair<int, int>>>& GetColliders() const noexcept { return colliders; }

		virtual void Init() = 0;
		virtual void ReplaceAnimals() = 0;
		virtual void ReplaceBonusMalus() = 0;

		void EraseAllBoostsAndMysteryBoxes();
		void EraseAllMysteryBoxes();
		void EraseAllBoosts();

		void InitBoosts(std::string filePath, ObjectType objectType, bool isInBiomeA);
		void InitMysteryBoxes(std::string filePath, bool isInBiomeA);
		void AddMysteryBoxes(std::string filePath, bool isInBiomeA);
		void OnMysteryBoxTaken() noexcept { takenMysteryBoxCount++; }

		void SimulateGravity();

		void RemoveAllActorsFromPhysXScene();
		void AddDynamicsActorsToPhysXScene();

		void UpdateStaticActorsFromPhysXScene();
		void RemoveStaticActorsFromPhysXScene();
		void AddStaticActorsToPhysXScene();

		void Update();

		void Draw();
		void DrawShadowMap(LightId lightId);

		void CreateVisTrigger(physx::PxQuat quat, OBJLoader& loader, bool isInBiomeA, ObjectType objectType);
		void RemoveVisTrigger(void* userdata);
		bool IsQuatFree(physx::PxQuat quat);
	};
} // namespace RocketRace
