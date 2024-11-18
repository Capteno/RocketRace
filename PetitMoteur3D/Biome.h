#pragma once
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/StaticMeshObject.h"

class Biome
{
private:
    std::vector<PhysXStaticObject*> invTriggers; // Triggers invisibles
    std::vector<StaticMeshObject*> visTriggers;  // Triggers visibles
    // std::vector<Animal*> animals;
    std::vector<StaticMeshObject*> colliders;
    std::vector<DirectXMeshObject*> backSets; // Décors arrières

public:
    Biome() = default;
    ~Biome() = default;

    // Getters
    const std::vector<PhysXStaticObject*>&  GetInvTriggers() const { return invTriggers; }
    const std::vector<StaticMeshObject*>&   GetVisTriggers() const { return visTriggers; }
    //const std::vector<Animal*>&   GetAnimals() const { return animals; }
    const std::vector<StaticMeshObject*>&   GetColliders() const { return colliders; }
    const std::vector<DirectXMeshObject*>&  GetBackSets() const { return backSets; }

	void InitBiomeCold();
	void InitBiomeWarm();

	void SimulateGravity();

	void Update();

	void Anime(float tempsEcoule);

	void Draw();

	void Cleanup() {
		for (auto& trigger : invTriggers) {
			delete trigger;
			trigger = nullptr;
		}
		invTriggers.clear();

		for (auto& trigger : visTriggers) {
			delete trigger;
			trigger = nullptr;
		}
		visTriggers.clear();

		// for (auto& animal : animals) {
		//     delete animal;
		//	   animal = nullptr;
		// }
		// animals.clear();

		for (auto& collider : colliders) {
			delete collider;
			collider = nullptr;
		}
		colliders.clear();

		for (auto& backSet : backSets) {
			delete backSet;
			backSet = nullptr;
		}
		backSets.clear();
	}
};
