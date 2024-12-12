#include "stdafx.h"
#include "HandleContact.h"

#include "CameraManager.h"
#include "PlanetManager.h"
#include "InputManager.h"
#include "VehicleManager.h"
#include "PostFXManager.h"

#include "Vache.h"
#include "Penguin.h"
#include "MoteurWindows.h"

// ==================================================================================================================================================== //
// ================================================================= ON CONTACT MODIFY ================================================================ //
// ==================================================================================================================================================== //

void HandleContact::onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs) {
    for (PxU32 i = 0; i < nbPairs; ++i) {

        const PxShape* shape0       = pairs[i].shape[0];
        const PxShape* shape1       = pairs[i].shape[1];
        const PxFilterData filterData0    = shape0->getSimulationFilterData();
        const PxFilterData filterData1    = shape1->getSimulationFilterData();

        bool isVehicle_Vache        =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eVache) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eVache);
        bool isVehicle_Penguin      =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePenguin) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePenguin);
        bool isVehicle_Haybale      =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHayBale) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHayBale);
        bool isVehicle_HardObject   =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHardObject) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHardObject);

        if (isVehicle_Penguin) {
            onContactModifyPenguin(shape0, shape1);
        }
        else if (isVehicle_Vache) {
            onContactModifyCow(shape0, shape1);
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

        if (vache) {    // Si l'actor 0 est la vache
            vache->SetIsHit(true);
        }
        else {          // Si l'actor 1 est la vache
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

        if (penguin) {      // Si l'actor 0 est le pingouin
            penguin->SetIsHit(true);
        }
        else {              // Si l'actor 1 est le pingouin
            PxActor* actor1 = shape1->getActor();

            if (actor1) {
                penguin = static_cast<Penguin*>(actor1->userData);
                if (penguin) { penguin->SetIsHit(true); }
            }
        }
    }
    AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Animaux/Penguin");
}

// ==================================================================================================================================================== //
// ==================================================================== ON TRIGGER ==================================================================== //
// ==================================================================================================================================================== //

void HandleContact::onTrigger(PxTriggerPair* pairs, PxU32 count) {

    const PxTriggerPair& current = *pairs++;
    if (current.status & PxPairFlag::eNOTIFY_TOUCH_FOUND) {

        PxShape* triggerShape = current.triggerShape;
        PxShape* otherShape = current.otherShape;

        const PxFilterData& filterData0 = triggerShape->getSimulationFilterData();
        const PxFilterData& filterData1 = otherShape->getSimulationFilterData();

        bool isVehicle_TriggChgBio  =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerChangingBiome) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerChangingBiome);

        bool isVehicle_EntryTunnel  =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerEntryTunnel) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerEntryTunnel);

        bool isVehicle_ExitTunnel   =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerExitTunnel) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerExitTunnel);

        bool isVehicule_Boost       =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerBoost) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerBoost);

        bool isVehicule_MysterieBox =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerMysterieBox) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerMysterieBox);

        bool isVehicle_Storm        =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerStorm) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerStorm);

        bool isVache_TriggGoalVache =   (filterData0.word0 == STypeObject::eVache    && filterData1.word0 == STypeObject::eTriggerGoalVache) ||
                                        (filterData1.word0 == STypeObject::eVache    && filterData0.word0 == STypeObject::eTriggerGoalVache);

        if (isVehicle_TriggChgBio) {
            PlanetManager::GetInstance().SetIsChangingBiome(true);
        }

        if (isVehicule_Boost) {
            VehicleManager::GetInstance().SetIsTakingBoost(true);
            PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);
        }

        if (isVehicule_MysterieBox) {
            onTriggerMysterieBox(triggerShape);
        }

        if (isVehicle_Storm && stormContact) {
            MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
            Chronometer::GetInstance().Pause();
        }

        if (isVehicle_EntryTunnel) {
            if (!VehicleManager::GetInstance().IsInTunnel()) {
                AudioManager::GetInstance().OnVehicleEntryTunnel();
                VehicleManager::GetInstance().SetIsInTunnel(true);
            }
            else {
                AudioManager::GetInstance().OnVehicleExitTunnel();
                VehicleManager::GetInstance().SetIsInTunnel(false);
            }
        }

        if (isVehicle_ExitTunnel) {
            if (VehicleManager::GetInstance().IsInTunnel()) {
                AudioManager::GetInstance().OnVehicleExitTunnel();
                VehicleManager::GetInstance().SetIsInTunnel(false);
            }
        }

        if (isVache_TriggGoalVache) {
            AudioManager::GetInstance().PlayEvent("event:/ContactSounds/GOAL");
        }
    }
}

void HandleContact::onTriggerMysterieBox(PxShape* triggerShape) {
    const int nbRandom = std::rand() % 100;

    if (nbRandom > PROBA_BOOST) { VehicleManager::GetInstance().SetIsTakingBoost(true); }
    else {
        AudioManager::GetInstance().PlayEvent("event:/ContactSounds/Malus");

        const int nbRandomMalus = std::rand() % 100;

        // -- Else if pour le moment peut changer -- //

        if (nbRandomMalus < 20) {
            PostFXManager::GetInstance().SetPixelisation(!PostFXManager::GetInstance().GetPixelisation());
        }
        else if (nbRandomMalus < 40) {
            // Malus 2
        }
        else if (nbRandomMalus < 60) {
            // Malus 3
        }
        else if (nbRandomMalus < 80) {
            // Malus 4
        }
        else {
            // Malus 5
        }
    }

    PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);   // Suppression de l'acteur dans le vector du biome
    PlanetManager::GetInstance().GetCurrentBiome()->MysterieBoxTaken();                                     // Incrmentation du nombre de mysterie box prises
}

// ==================================================================================================================================================== //
// ==================================================================== ON CONTACT ==================================================================== //
// ==================================================================================================================================================== //

void HandleContact::onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs) {
    const PxVec3 vehiclePosition = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;

    for (PxU32 indicePair = 0; indicePair < nbPairs; ++indicePair) {

        const PxShape* shape0 = pairs[indicePair].shapes[0];
        const PxShape* shape1 = pairs[indicePair].shapes[1];
        PxFilterData filterData0 = shape0->getSimulationFilterData();
        PxFilterData filterData1 = shape1->getSimulationFilterData();

        bool isCamera_HardObject =  (filterData0.word0 == STypeObject::eCamera && filterData1.word0 == STypeObject::eHardObject) || 
                                    (filterData1.word0 == STypeObject::eCamera && filterData0.word0 == STypeObject::eHardObject);

        bool isVehicle_DeadZone  =  (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eDeadZone) ||
                                    (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eDeadZone);

        bool isVehicle_Vache     =  (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eVache) ||
                                    (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eVache);
        bool isVehicle_Penguin   =  (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePenguin) ||
                                    (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePenguin);
        if (isVehicle_DeadZone && deadZoneContact)    { onContactDeadZone(pairs, indicePair); }
    }
}

void HandleContact::onContactDeadZone(const PxContactPair* pairs, PxU32 indicePair) {
    const PxContactPair& pair = pairs[indicePair];
    if (pair.flags & PxContactPairFlag::eACTOR_PAIR_HAS_FIRST_TOUCH) {
        MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
        Chronometer::GetInstance().Pause();
    }
}