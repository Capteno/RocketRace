#include "stdafx.h"
#include "PhysX/HandleContact.h"

#include "Core/Moteur.h"
#include "Core/MoteurWindows.h"
#include "GameObject/TypeObject.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Space/Animaux/Penguin.h"
#include "Space/Animaux/PolarBear.h"
#include "Space/Animaux/Vache.h"
#include "Space/PlanetManager.h"
#include "Utils/Chronometer.h"
#include "Utils/Constantes.h"

#include <PxPhysicsAPI.h>

#include <cstdlib>

using namespace physx;

namespace PM3D
{
    // ==================================================================================================================================================== //
    // ================================================================= ON CONTACT MODIFY ================================================================ //
    // ==================================================================================================================================================== //

    void HandleContact::onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs) {
        for (PxU32 i = 0; i < nbPairs; ++i) {

            const PxShape* shape0       = pairs[i].shape[0];
            const PxShape* shape1       = pairs[i].shape[1];
            const PxFilterData filterData0    = shape0->getSimulationFilterData();
            const PxFilterData filterData1    = shape1->getSimulationFilterData();

            const bool isVehicle_Vache      = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eVache) ||
                                              (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eVache);

            const bool isVehicle_Penguin    = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePenguin) ||
                                              (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePenguin);

            const bool isVehicle_PolarBear  = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePolarBear) ||
                                              (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePolarBear);

            const bool isVehicle_Haybale    = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHayBale) ||
                                              (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHayBale);

            const bool isVehicle_HardObject = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHardObject) ||
                                              (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHardObject);

            if (isVehicle_Penguin) {
                onContactModifyPenguin(shape0, shape1);
            }
            else if (isVehicle_Vache) {
                onContactModifyCow(shape0, shape1);
            }
            else if (isVehicle_PolarBear) {
                onContactModifyPolarBear(shape0, shape1);
            }
            else if (isVehicle_Haybale) {
                AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Statics/Hay");
            }
            else if (isVehicle_HardObject) {
                AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Statics/HardObject");
            }
        }
    }

    void HandleContact::onContactModifyCow(const PxShape* shape0, const PxShape* shape1) {
        PxActor* actor0 = shape0->getActor();

        if (actor0) {
            Vache* vache = static_cast<Vache*>(actor0->userData);

            if (vache) { vache->SetIsHit(true); }   // Si l'actor 0 est la vache
            else {                                  // Si l'actor 1 est la vache
                PxActor* actor1 = shape1->getActor();

                if (actor1) {
                    vache = static_cast<Vache*>(actor1->userData);
                    if (vache) { vache->SetIsHit(true); }
                }
            }
        }
        AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Animaux/Cow");
    }

    void HandleContact::onContactModifyPenguin(const PxShape* shape0, const PxShape* shape1) {
        PxActor* actor0 = shape0->getActor();

        if (actor0) {
            Penguin* penguin = static_cast<Penguin*>(actor0->userData);

            if (penguin) { penguin->SetIsHit(true); }   // Si l'actor 0 est le pingouin
            else {                                      // Si l'actor 1 est le pingouin
                PxActor* actor1 = shape1->getActor();

                if (actor1) {
                    penguin = static_cast<Penguin*>(actor1->userData);
                    if (penguin) { penguin->SetIsHit(true); }
                }
            }
        }
        AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Animaux/Penguin");
    }

    void HandleContact::onContactModifyPolarBear(const PxShape* shape0, const PxShape* shape1) {
        PxActor* actor0 = shape0->getActor();

        if (actor0) {
            PolarBear* polarBear = static_cast<PolarBear*>(actor0->userData);

            if (polarBear) { polarBear->SetIsHit(true); }   // Si l'actor 0 est l'ours
            else {                                          // Si l'actor 1 est l'ours
                PxActor* actor1 = shape1->getActor();

                if (actor1) {
                    polarBear = static_cast<PolarBear*>(actor1->userData);
                    if (polarBear) { polarBear->SetIsHit(true); }
                }
            }
        }
        AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Animaux/Bear");
    }

    // ==================================================================================================================================================== //
    // ==================================================================== ON TRIGGER ==================================================================== //
    // ==================================================================================================================================================== //

    void HandleContact::onTrigger(PxTriggerPair* pairs, PxU32 count) {
        // PhysX regroupe tous les triggers d'un pas de simulation : traiter chaque paire, pas seulement la première
        for (PxU32 i = 0; i < count; ++i) {
            onTriggerPair(pairs[i]);
        }
    }

    void HandleContact::onTriggerPair(const PxTriggerPair& current) {
        if (current.status & PxPairFlag::eNOTIFY_TOUCH_FOUND) {

            PxShape* triggerShape = current.triggerShape;
            PxShape* otherShape = current.otherShape;

            const PxFilterData& filterData0 = triggerShape->getSimulationFilterData();
            const PxFilterData& filterData1 = otherShape->getSimulationFilterData();

            const bool isVehicle_TriggChgBio      =     (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerChangingBiome) ||
                                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerChangingBiome);

            const bool isVehicle_EntryTunnel      =     (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerEntryTunnel) ||
                                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerEntryTunnel);

            const bool isVehicle_ExitTunnel        =    (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerExitTunnel) ||
                                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerExitTunnel);

            const bool isVehicule_Boost           =     (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerBoost) ||
                                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerBoost);

            const bool isVehicule_SuperBoost      =     (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerSuperBoost) ||
                                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerSuperBoost);

            const bool isVehicule_SuperSuperBoost =     (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerSuperSuperBoost) ||
                                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerSuperSuperBoost);

            const bool isVehicule_MysterieBox     =     (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerMysterieBox) ||
                                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerMysterieBox);

            const bool isVehicle_Storm            =     (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerStorm) ||
                                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerStorm);

            const bool isVache_TriggGoalVache     =     (filterData0.word0 == STypeObject::eVache && filterData1.word0 == STypeObject::eTriggerGoalVache) ||
                                                        (filterData1.word0 == STypeObject::eVache && filterData0.word0 == STypeObject::eTriggerGoalVache);

            if (isVehicle_TriggChgBio) {
                PlanetManager::GetInstance().SetIsChangingBiome(true);
                VehicleManager::GetInstance().GetVehicle()->LevelUp();
                return;
            }

            if (isVehicule_Boost) {
                BonusMalusManager::GetInstance().Boost();
                PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
                return;
            }

            if (isVehicule_SuperBoost) {
                BonusMalusManager::GetInstance().SuperBoost();
                PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
                return;
            }

            if (isVehicule_SuperSuperBoost) {
                BonusMalusManager::GetInstance().SuperSuperBoost();
                PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
                return;
            }

            if (isVehicule_MysterieBox) {
                onTriggerMysterieBox(triggerShape);
                return;
            }

            if (isVehicle_Storm && stormContact) {
                MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
                Chronometer::GetInstance().Pause();
                MoteurWindows::GetInstance().SaveScore(Chronometer::GetInstance().Elapsed());
                return;
            }

            if (isVehicle_EntryTunnel) {
                if (!VehicleManager::GetInstance().GetVehicle()->IsInTunnel()) {
                    AudioManager::GetInstance().OnVehicleEntryTunnel();
                    UIManager::GetInstance().UpdateTimeHalfTurn();
                    VehicleManager::GetInstance().GetVehicle()->SetIsInTunnel(true);
                }
                else {
                    AudioManager::GetInstance().OnVehicleExitTunnel();
                    VehicleManager::GetInstance().GetVehicle()->SetIsInTunnel(false);
                }
                return;
            }

            if (isVehicle_ExitTunnel) {
                if (VehicleManager::GetInstance().GetVehicle()->IsInTunnel()) {
                    AudioManager::GetInstance().OnVehicleExitTunnel();
                    VehicleManager::GetInstance().GetVehicle()->SetIsInTunnel(false);
                }
                if (VehicleManager::GetInstance().GetVehicle()->GetLevel() == 3) {
                    AudioManager::GetInstance().PlayLoadedEvent("event:/Event/EruptionVolcan");
                }
                return;
            }

            if (isVache_TriggGoalVache) {
                AudioManager::GetInstance().PlayEvent("event:/ContactSounds/GOAL");
                return;
            }
        }
    }

    void HandleContact::onTriggerMysterieBox(PxShape* triggerShape) {
        const int nbRandom = std::rand() % 100;

        if (nbRandom < PROBA_BOOST) { BonusMalusManager::GetInstance().Boost(); }
        else {
            AudioManager::GetInstance().PlayEvent("event:/ContactSounds/Malus");

            const int nbRandomMalus = std::rand() % 100;

            // -- Else if pour le moment peut changer -- //

            if (nbRandomMalus < 25) {
    			BonusMalusManager::GetInstance().Resize();
            }
            else if (nbRandomMalus < 50) {
                BonusMalusManager::GetInstance().ColorEffect();
            }
            else if (nbRandomMalus < 75) {
    			BonusMalusManager::GetInstance().Pixelisation();
            }
            else if (nbRandomMalus < 100) {
    			BonusMalusManager::GetInstance().Night();
            }
        }

        PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);   // Suppression de l'acteur dans le vector du biome
        PlanetManager::GetInstance().GetCurrentBiome()->MysterieBoxTaken();                                     // Incrémentation du nombre de mysterie box prises
    }

    // ==================================================================================================================================================== //
    // ==================================================================== ON CONTACT ==================================================================== //
    // ==================================================================================================================================================== //

    void HandleContact::onContact(const PxContactPairHeader& /*pairHeader*/, const PxContactPair* pairs, PxU32 nbPairs) {
        const PxVec3 vehiclePosition = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;

        for (PxU32 indicePair = 0; indicePair < nbPairs; ++indicePair) {

            const PxShape* shape0 = pairs[indicePair].shapes[0];
            const PxShape* shape1 = pairs[indicePair].shapes[1];
            PxFilterData filterData0 = shape0->getSimulationFilterData();
            PxFilterData filterData1 = shape1->getSimulationFilterData();

            bool isVehicle_DeadZone  =  (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eDeadZone) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eDeadZone);

            bool isVehicle_IceZoneIn = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceIn) ||
                                       (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceIn);
            bool isVehicle_IceZoneOut = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceOut) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceOut);

            if (isVehicle_DeadZone && deadZoneContact)    { onContactDeadZone(pairs, indicePair); }

            if (isVehicle_IceZoneIn) {
                const PxContactPair& cp = pairs[indicePair];

                if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) { // Si c'est un contact avec le body
                    if (!GetIceZoneTrigger()) {
                        SetIceZoneTrigger(true);
                        VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable(true);
                    }
                }
            }

            if (isVehicle_IceZoneOut) {
                const PxContactPair& cp = pairs[indicePair];

                if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) { // Si c'est un contact avec le body
                    if (GetIceZoneTrigger()) {
                        SetIceZoneTrigger(false);
                        VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable(false);
                    }
                }
            }
        }
    }

    void HandleContact::onContactDeadZone(const PxContactPair* pairs, PxU32 indicePair) {
        const PxContactPair& pair = pairs[indicePair];
        if (pair.flags & PxContactPairFlag::eACTOR_PAIR_HAS_FIRST_TOUCH) {
            MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
            Chronometer::GetInstance().Pause();
            MoteurWindows::GetInstance().SaveScore(Chronometer::GetInstance().Elapsed());
        }
    }
} // namespace PM3D
