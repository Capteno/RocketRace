#include "stdafx.h"
#include "PhysX/ContactListener.h"

#include "Core/WindowsEngine.h"
#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Space/Animals/Cow.h"
#include "Space/Animals/Penguin.h"
#include "Space/Animals/PolarBear.h"
#include "Space/PlanetManager.h"
#include "Utils/Chronometer.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <cstdlib>

using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// ================================================================= ON CONTACT MODIFY ================================================================ //
	// ==================================================================================================================================================== //

	void ContactListener::onContactModify(PxContactModifyPair* const pairs, PxU32 pairCount) {
		for (PxU32 i = 0; i < pairCount; ++i) {

			const PxShape* shape0       = pairs[i].shape[0];
			const PxShape* shape1       = pairs[i].shape[1];
			const PxFilterData filterData0    = shape0->getSimulationFilterData();
			const PxFilterData filterData1    = shape1->getSimulationFilterData();

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Penguin)) {
				OnContactModifyPenguin(shape0, shape1);
			}
			else if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Cow)) {
				OnContactModifyCow(shape0, shape1);
			}
			else if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::PolarBear)) {
				OnContactModifyPolarBear(shape0, shape1);
			}
			else if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::HayBale)) {
				AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Statics/Hay");
			}
			else if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::HardObject)) {
				AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Statics/HardObject");
			}
		}
	}

	void ContactListener::OnContactModifyCow(const PxShape* shape0, const PxShape* shape1) {
		PxActor* actor0 = shape0->getActor();

		if (actor0) {
			Cow* cow = static_cast<Cow*>(actor0->userData);

			if (cow) { cow->SetHit(true); }   // Si l'actor 0 est la vache
			else {                                  // Si l'actor 1 est la vache
				PxActor* actor1 = shape1->getActor();

				if (actor1) {
					cow = static_cast<Cow*>(actor1->userData);
					if (cow) { cow->SetHit(true); }
				}
			}
		}
		AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Animaux/Cow");
	}

	void ContactListener::OnContactModifyPenguin(const PxShape* shape0, const PxShape* shape1) {
		PxActor* actor0 = shape0->getActor();

		if (actor0) {
			Penguin* penguin = static_cast<Penguin*>(actor0->userData);

			if (penguin) { penguin->SetHit(true); }   // Si l'actor 0 est le pingouin
			else {                                      // Si l'actor 1 est le pingouin
				PxActor* actor1 = shape1->getActor();

				if (actor1) {
					penguin = static_cast<Penguin*>(actor1->userData);
					if (penguin) { penguin->SetHit(true); }
				}
			}
		}
		AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Animaux/Penguin");
	}

	void ContactListener::OnContactModifyPolarBear(const PxShape* shape0, const PxShape* shape1) {
		PxActor* actor0 = shape0->getActor();

		if (actor0) {
			PolarBear* polarBear = static_cast<PolarBear*>(actor0->userData);

			if (polarBear) { polarBear->SetHit(true); }   // Si l'actor 0 est l'ours
			else {                                          // Si l'actor 1 est l'ours
				PxActor* actor1 = shape1->getActor();

				if (actor1) {
					polarBear = static_cast<PolarBear*>(actor1->userData);
					if (polarBear) { polarBear->SetHit(true); }
				}
			}
		}
		AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Animaux/Bear");
	}

	// ==================================================================================================================================================== //
	// ==================================================================== ON TRIGGER ==================================================================== //
	// ==================================================================================================================================================== //

	void ContactListener::onTrigger(PxTriggerPair* pairs, PxU32 count) {
		// PhysX regroupe tous les triggers d'un pas de simulation : traiter chaque paire, pas seulement la première
		for (PxU32 i = 0; i < count; ++i) {
			OnTriggerPair(pairs[i]);
		}
	}

	void ContactListener::OnTriggerPair(const PxTriggerPair& current) {
		if (current.status & PxPairFlag::eNOTIFY_TOUCH_FOUND) {

			PxShape* triggerShape = current.triggerShape;
			PxShape* otherShape = current.otherShape;

			const PxFilterData& filterData0 = triggerShape->getSimulationFilterData();
			const PxFilterData& filterData1 = otherShape->getSimulationFilterData();

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::ChangingBiome)) {
				PlanetManager::GetInstance().SetChangingBiome(true);
				VehicleManager::GetInstance().GetVehicle()->LevelUp();
				return;
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Boost)) {
				BonusMalusManager::GetInstance().Boost();
				PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
				return;
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::SuperBoost)) {
				BonusMalusManager::GetInstance().SuperBoost();
				PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
				return;
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::SuperSuperBoost)) {
				BonusMalusManager::GetInstance().SuperSuperBoost();
				PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
				return;
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::MysteryBox)) {
				OnTriggerMysteryBox(triggerShape);
				return;
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Storm) && isStormContactEnabled) {
				WindowsEngine::GetInstance().SetGameState(GameState::EndScreen);
				Chronometer::GetInstance().Pause();
				WindowsEngine::GetInstance().SaveScore(Chronometer::GetInstance().Elapsed());
				return;
			}

			// Les triggers sont retirés/remis dans la scène à chaque image (UpdateStaticActorsFromPhysXScene) :
			// PhysX renvoie une entrée par image tant que la voiture les chevauche. Entrée et sortie ne font
			// donc que fixer l'état, sans le basculer, pour que les appels en double n'aient aucun effet.
			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::EntryTunnel)) {
				if (!VehicleManager::GetInstance().GetVehicle()->IsInTunnel()) {
					AudioManager::GetInstance().OnVehicleEntryTunnel();
					UIManager::GetInstance().UpdateTimeHalfTurn();
					VehicleManager::GetInstance().GetVehicle()->SetInTunnel(true);
				}
				return;
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::ExitTunnel)) {
				if (VehicleManager::GetInstance().GetVehicle()->IsInTunnel()) {
					AudioManager::GetInstance().OnVehicleExitTunnel();
					VehicleManager::GetInstance().GetVehicle()->SetInTunnel(false);
					if (VehicleManager::GetInstance().GetVehicle()->GetLevel() == 3) {
						AudioManager::GetInstance().PlayLoadedEvent("event:/Event/EruptionVolcan");
					}
				}
				return;
			}

			if (IsPair(filterData0, filterData1, ObjectType::Cow, ObjectType::GoalCow)) {
				AudioManager::GetInstance().PlayEvent("event:/ContactSounds/GOAL");
				return;
			}
		}
	}

	void ContactListener::OnTriggerMysteryBox(PxShape* triggerShape) {
		const int randomCount = std::rand() % 100;

		if (randomCount < PROBA_BOOST) { BonusMalusManager::GetInstance().Boost(); }
		else {
			AudioManager::GetInstance().PlayEvent("event:/ContactSounds/Malus");

			const int randomMalusCount = std::rand() % 100;

			// -- Else if pour le moment peut changer -- //

			if (randomMalusCount < 25) {
				BonusMalusManager::GetInstance().Resize();
			}
			else if (randomMalusCount < 50) {
				BonusMalusManager::GetInstance().RainbowOutline();
			}
			else if (randomMalusCount < 75) {
				BonusMalusManager::GetInstance().Pixelation();
			}
			else if (randomMalusCount < 100) {
				BonusMalusManager::GetInstance().Night();
			}
		}

		PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);   // Suppression de l'acteur dans le vector du biome
		PlanetManager::GetInstance().GetCurrentBiome()->OnMysteryBoxTaken();                                     // Incrémentation du nombre de mysterie box prises
	}

	// ==================================================================================================================================================== //
	// ==================================================================== ON CONTACT ==================================================================== //
	// ==================================================================================================================================================== //

	void ContactListener::onContact(const PxContactPairHeader& /*pairHeader*/, const PxContactPair* pairs, PxU32 pairCount) {
		const PxVec3 vehiclePosition = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;

		for (PxU32 indexPair = 0; indexPair < pairCount; ++indexPair) {

			const PxShape* shape0 = pairs[indexPair].shapes[0];
			const PxShape* shape1 = pairs[indexPair].shapes[1];
			const PxFilterData filterData0 = shape0->getSimulationFilterData();
			const PxFilterData filterData1 = shape1->getSimulationFilterData();

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::DeadZone) && isDeadZoneContactEnabled) { OnContactDeadZone(pairs, indexPair); }

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::IceIn)) {
				const PxContactPair& cp = pairs[indexPair];

				if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) { // Si c'est un contact avec le body
					if (!IsInIceZone()) {
						SetInIceZone(true);
						VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable(true);
					}
				}
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::IceOut)) {
				const PxContactPair& cp = pairs[indexPair];

				if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) { // Si c'est un contact avec le body
					if (IsInIceZone()) {
						SetInIceZone(false);
						VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable(false);
					}
				}
			}
		}
	}

	void ContactListener::OnContactDeadZone(const PxContactPair* pairs, PxU32 indexPair) {
		const PxContactPair& pair = pairs[indexPair];
		if (pair.flags & PxContactPairFlag::eACTOR_PAIR_HAS_FIRST_TOUCH) {
			WindowsEngine::GetInstance().SetGameState(GameState::EndScreen);
			Chronometer::GetInstance().Pause();
			WindowsEngine::GetInstance().SaveScore(Chronometer::GetInstance().Elapsed());
		}
	}
} // namespace RocketRace
