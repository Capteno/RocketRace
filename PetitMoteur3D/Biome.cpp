#include "stdafx.h"
#include "Biome.h"
#include "PhysXManager.h"
#include "TextureManager.h"
#include "MoteurWindows.h"



void Biome::InitBiomeCold() {

	// ============================================================================================================================================== MUR FIN DE COURSE ( NE RESTERA PAS )

	// Constantes pour le mur
	const PxTransform transformMur(PxVec3(0.0f, -515.0f, 0.0f));
	const PxTransform transformMurTest(PxVec3(0.0f, 515.0f, -125.0f));
	const float xMur = 100.0f;
	const float yMur = 50.0f;
	const float zMur = 10.0f;

	// Création de l'objet physx
	PxRigidStatic* pPhysXMur = PhysXManager::GetInstance().CreateBoxRigidStatic(transformMur, xMur, yMur, zMur, STypeObject::eRespawnCollader);

	if (pPhysXMur != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXMur);

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur, yMur, zMur, MoteurWindows::GetInstance().GetDispositif());
		pMeshMur->SetTexture(TextureManager::GetInstance().GetNewTexture(L"Textures/Lignearrivee.dds", MoteurWindows::GetInstance().GetDispositif()));

		// Création du StaticMeshObject
		colliders.push_back(new StaticMeshObject(std::move(pMeshMur), pPhysXMur, SWhenRendSimul::eRendSimulBiomeA));
	}

	// ============================================================================================================================================== MUR TEST ( NE RESTERA PAS )

	//// Création de l'objet physx
	//PxRigidStatic* pPhysXMurTest = PhysXManager::GetInstance().CreateBoxRigidStatic(transformMurTest, xMur + 50.0f, yMur, zMur +50.0f, STypeObject::eHardObject);

	//if (pPhysXMurTest != nullptr) {
	//	PhysXManager::GetInstance().GetScene()->addActor(*pPhysXMurTest);

	//	// Création du mesh
	//	std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur + 50.0f, yMur, zMur + 50.0f, MoteurWindows::GetInstance().GetDispositif());
	//	pMeshMur->SetTexture(TextureManager::GetInstance().GetNewTexture(L"Textures/Lignearrivee.dds", MoteurWindows::GetInstance().GetDispositif()));

	//	// Création du StaticMeshObject
	//	StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshMur), pPhysXMurTest, SWhenRendSimul::eRendSimulBiomeA);
	//	pPlanet->GetBiomeWarm()->AddCollider(pObjectMur);
	//}

}

void Biome::InitBiomeWarm() {
}

void Biome::SimulateGravity() {
}

void Biome::Update() {
}

void Biome::Anime(float tempsEcoule) {
}

void Biome::Draw() {
	for (auto& pCollider : colliders) {
		pCollider->GetMesh()->Draw();
	}

	for (auto& pBackSet : backSets) {
		pBackSet->GetMesh()->Draw();
	}

	for (auto& pVisTrigger : visTriggers) {
		pVisTrigger->GetMesh()->Draw();
	}
}