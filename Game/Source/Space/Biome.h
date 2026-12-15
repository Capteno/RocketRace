#pragma once
#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "Light/LightId.h"
#include "Render/Mesh.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <string>
#include <vector>

namespace RocketRace
{
	// Un quaternion (x y z w, non normalisé) par ligne d'un .txt exporté de Blender
	std::vector<physx::PxQuat> ReadPlacements(const std::string& path);

	class Biome
	{
	private:
		static float time;

	protected:
		// Triggers
		std::vector<PhysicsBody> invTriggers;										// Triggers invisibles
		std::vector<std::unique_ptr<GameObject>> visTriggers;						// Triggers visibles
		std::vector<std::unique_ptr<GameObject>> visTriggersToDelete;				// Triggers visibles ramassés, détruits après la simulation PhysX

		// Décor et obstacles
		std::vector<std::unique_ptr<GameObject>> animals;
		std::vector<std::unique_ptr<Drawable>> backdrops;							// Décors arrière
		std::vector<std::pair<std::unique_ptr<GameObject>, std::pair<int, int>>> colliders;	// Obstacles + tours (premier, dernier) où ils sont actifs

		unsigned int takenMysteryBoxCount = 0;

		void AddTrigger(const physx::PxTransform& transform, ObjectType objectType);		// Trigger invisible, ajouté tout de suite à la scène
		static void ResetAnimal(GameObject& animal, const physx::PxTransform& transform);	// Repose l'animal, vitesses à zéro

	public:
		// ===== Cycle de vie =====
		Biome() = default;
		~Biome() = default;

		virtual void Init() = 0;
		virtual void ReplaceAnimals() = 0;
		virtual void ReplaceBonusMalus() = 0;

		// ===== Mise à jour =====
		void SimulateGravity();
		void Update();

		// ===== Rendu =====
		void Draw();
		void DrawShadowMap(LightId lightId);

		// ===== Boosts et boîtes mystère =====
		void EraseAllBoostsAndMysteryBoxes();
		void InitBoosts(std::string filePath, ObjectType objectType, bool isActiveAtStart);
		void EraseAllBoosts();
		void InitMysteryBoxes(std::string filePath, bool isActiveAtStart);
		void AddMysteryBoxes(std::string filePath, bool isActiveAtStart);
		void EraseAllMysteryBoxes();
		void OnMysteryBoxTaken() noexcept { takenMysteryBoxCount++; }

		// ===== Triggers visibles =====
		void CreateVisTrigger(physx::PxQuat quat, const Mesh& mesh, bool isActiveAtStart, ObjectType objectType);
		void RemoveVisTrigger(void* userdata);
		bool IsQuatFree(physx::PxQuat quat);

		// ===== Scène PhysX =====
		void RemoveAllActorsFromPhysXScene();
		void AddDynamicsActorsToPhysXScene();
		void UpdateStaticActorsFromPhysXScene();
		void RemoveStaticActorsFromPhysXScene();
		void AddStaticActorsToPhysXScene();

		// ===== Accesseurs =====
		std::vector<std::unique_ptr<GameObject>>& GetVisTriggersToDelete() noexcept { return visTriggersToDelete; }
		const std::vector<std::unique_ptr<GameObject>>& GetAnimals() const noexcept { return animals; }
	};
} // namespace RocketRace
