#include "stdafx.h"
#include "PhysX/ContactListener.h"

#include "Audio/AudioManager.h"
#include "Core/WindowsEngine.h"
#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Gameplay/GameState.h"
#include "Gameplay/ScoreManager.h"
#include "Space/Animals/Animal.h"
#include "Space/PlanetManager.h"
#include "UI/UIManager.h"
#include "Utils/Chronometer.h"
#include "Utils/Constants.h"
#include "Utils/Random.h"

#include <PxPhysicsAPI.h>

using namespace physx;

namespace RocketRace
{
	namespace
	{
		// onContactModify est appelé à chaque pas tant que le contact dure : sans ce test,
		// frotter un mur relancerait le son depuis le début 60 fois par seconde
		void PlayContactSound(const char* sound)
		{
			if (!AudioManager::GetInstance().IsEventPlaying(sound)) {
				AudioManager::GetInstance().PlayLoadedEvent(sound);
			}
		}
	}

	// ==================================================================================================================================================== //
	// ================================================================= ON CONTACT MODIFY ================================================================ //
	// ==================================================================================================================================================== //

	void ContactListener::onContactModify(PxContactModifyPair* const pairs, PxU32 pairCount) {
		for (PxU32 i = 0; i < pairCount; ++i) {
			const PxShape* shape0 = pairs[i].shape[0];
			const PxShape* shape1 = pairs[i].shape[1];
			const PxFilterData filterData0 = shape0->getSimulationFilterData();
			const PxFilterData filterData1 = shape1->getSimulationFilterData();

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Penguin)) {
				OnContactModifyAnimal(shape0, shape1, "event:/ContactSounds/Animaux/Penguin");
			}
			else if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Cow)) {
				OnContactModifyAnimal(shape0, shape1, "event:/ContactSounds/Animaux/Cow");
			}
			else if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::PolarBear)) {
				OnContactModifyAnimal(shape0, shape1, "event:/ContactSounds/Animaux/Bear");
			}
			else if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::HayBale)) {
				PlayContactSound("event:/ContactSounds/Statics/Hay");
			}
			else if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::HardObject)) {
				PlayContactSound("event:/ContactSounds/Statics/HardObject");
			}
		}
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

	// ==================================================================================================================================================== //
	// ==================================================================== ON CONTACT ==================================================================== //
	// ==================================================================================================================================================== //

	void ContactListener::onContact(const PxContactPairHeader& /*pairHeader*/, const PxContactPair* pairs, PxU32 pairCount) {
		for (PxU32 indexPair = 0; indexPair < pairCount; ++indexPair) {
			const PxShape* shape0 = pairs[indexPair].shapes[0];
			const PxShape* shape1 = pairs[indexPair].shapes[1];
			const PxFilterData filterData0 = shape0->getSimulationFilterData();
			const PxFilterData filterData1 = shape1->getSimulationFilterData();

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::DeadZone) && isDeadZoneContactEnabled) {
				OnContactDeadZone(pairs, indexPair);
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::IceIn)) {
				const PxContactPair& cp = pairs[indexPair];

				if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) {
					if (!IsInIceZone()) {
						SetInIceZone(true);
						VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable(true);
					}
				}
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::IceOut)) {
				const PxContactPair& cp = pairs[indexPair];

				if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) {
					if (IsInIceZone()) {
						SetInIceZone(false);
						VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable(false);
					}
				}
			}
		}
	}

	// ==================================================================================================================================================== //
	// ================================================================= FONCTIONS PRIVÉES ================================================================ //
	// ==================================================================================================================================================== //

	// IsPair accepte les deux ordres : l'animal est la forme qui n'est pas le véhicule.
	// Son acteur porte l'Animal dans userData (posé par le constructeur d'Animal).
	void ContactListener::OnContactModifyAnimal(const PxShape* shape0, const PxShape* shape1, const char* sound) {
		const bool isVehicle0 = shape0->getSimulationFilterData().word0 == ToIndex(ObjectType::Vehicle);
		const PxActor* animalActor = (isVehicle0 ? shape1 : shape0)->getActor();

		if (Animal* animal = static_cast<Animal*>(animalActor->userData)) {
			animal->SetHit(true);
		}

		PlayContactSound(sound);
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

			constexpr std::pair<ObjectType, BoostTier> boosts[] = {
				{ ObjectType::Boost,			BoostTier::Boost },
				{ ObjectType::SuperBoost,		BoostTier::SuperBoost },
				{ ObjectType::SuperSuperBoost,	BoostTier::SuperSuperBoost },
			};
			for (const auto& [boostType, tier] : boosts) {
				if (IsPair(filterData0, filterData1, ObjectType::Vehicle, boostType)) {
					BonusMalusManager::GetInstance().Boost(tier);
					PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
					return;
				}
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::MysteryBox)) {
				OnTriggerMysteryBox(triggerShape);
				return;
			}

			if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Storm) && isStormContactEnabled) {
				OnVehicleDeath();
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
		const int randomCount = Random::Int(0, 99);

		if (randomCount < PROBA_BOOST) {
			BonusMalusManager::GetInstance().Boost(BoostTier::Boost);
		}
		else {
			AudioManager::GetInstance().PlayEvent("event:/ContactSounds/Malus");

			const int randomMalusCount = Random::Int(0, 99);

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

		PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
		PlanetManager::GetInstance().GetCurrentBiome()->OnMysteryBoxTaken();
	}

	void ContactListener::OnContactDeadZone(const PxContactPair* pairs, PxU32 indexPair) {
		const PxContactPair& pair = pairs[indexPair];

		if (pair.flags & PxContactPairFlag::eACTOR_PAIR_HAS_FIRST_TOUCH) {
			OnVehicleDeath();
		}
	}

	void ContactListener::OnVehicleDeath() {
		WindowsEngine::GetInstance().SetGameState(GameState::EndScreen);
		BonusMalusManager::GetInstance().Reset();	// le prochain Update termine les effets en cours
		Chronometer::GetInstance().Pause();
		ScoreManager::GetInstance().Save(Chronometer::GetInstance().Elapsed());
	}
} // namespace RocketRace
