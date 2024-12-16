#include "stdafx.h"
#include "HandleContact.h"

#include "CameraManager.h"
#include "PlanetManager.h"
#include "InputManager.h"
#include "VehicleManager.h"
#include "PostFXManager.h"
#include "BonusMalusManager.h"

#include "Vache.h"
#include "Penguin.h"
#include "PolarBear.h"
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
        bool isVehicle_PolarBear    =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePolarBear) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePolarBear);
        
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

void HandleContact::onContactModifyPolarBear(const PxShape* shape0, const PxShape* shape1) {
    PxActor* actor0 = shape0->getActor();

    if (actor0) {
        PolarBear* polarBear = static_cast<PolarBear*>(actor0->userData);

        if (polarBear) {      // Si l'actor 0 est l'ours
            polarBear->SetIsHit(true);
        }
        else {              // Si l'actor 1 est l'ours
            PxActor* actor1 = shape1->getActor();

            if (actor1) {
                polarBear = static_cast<PolarBear*>(actor1->userData);
                if (polarBear) { polarBear->SetIsHit(true); }
            }
        }
    }
    //AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Animaux/PolarBear");
}

// ==================================================================================================================================================== //
// ==================================================================== ON TRIGGER ==================================================================== //
// ==================================================================================================================================================== //

void HandleContact::onTrigger(PxTriggerPair* pairs, PxU32 count) {
    //for (PxU32 i = 0; i < count; ++i) {
        //const PxTriggerPair& current = pairs[i];
        const PxTriggerPair& current = *pairs++;

        if (current.status & PxPairFlag::eNOTIFY_TOUCH_FOUND) {

            PxShape* triggerShape = current.triggerShape;
            PxShape* otherShape = current.otherShape;

            const PxFilterData& filterData0 = triggerShape->getSimulationFilterData();
            const PxFilterData& filterData1 = otherShape->getSimulationFilterData();

            bool isVehicle_TriggChgBio = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerChangingBiome) ||
                (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerChangingBiome);

            bool isVehicle_EntryTunnel = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerEntryTunnel) ||
                (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerEntryTunnel);

            bool isVehicle_ExitTunnel = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerExitTunnel) ||
                (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerExitTunnel);

            bool isVehicule_Boost = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerBoost) ||
                (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerBoost);

            bool isVehicule_MysterieBox = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerMysterieBox) ||
                (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerMysterieBox);

            bool isVehicle_Storm = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerStorm) ||
                (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerStorm);

            bool isVache_TriggGoalVache = (filterData0.word0 == STypeObject::eVache && filterData1.word0 == STypeObject::eTriggerGoalVache) ||
                (filterData1.word0 == STypeObject::eVache && filterData0.word0 == STypeObject::eTriggerGoalVache);

            bool isVehicle_IceZoneIn = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceIn) ||
                (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceIn);


            if (isVehicle_TriggChgBio) {
                PlanetManager::GetInstance().SetIsChangingBiome(true);
                return;
            }

            if (isVehicule_Boost) {
                VehicleManager::GetInstance().GetVehicle()->SetIsTakingBoost(true);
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
                return;
            }

            if (isVache_TriggGoalVache) {
                AudioManager::GetInstance().PlayEvent("event:/ContactSounds/GOAL");
                return;
            }

            if (isVehicle_IceZoneIn && !GetIceZoneTrigger() && !wasTouchingIceZone) {
                SetIceZoneTrigger(true);
                VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable(true);
                wasTouchingIceZone = true;
                return;
            }
            
            //else if (!isVehicle_IceZoneIn && VehicleManager::GetInstance().GetVehicle()->IsOnIce()) {
            //    VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable();
            //}

            /*else if (isVehicle_IceZone && GetIceZoneContact()) {
                SetIceZoneContact(false);
                VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable();
            }*/
        }
        //else if (current.status & PxPairFlag::eNOTIFY_TOUCH_LOST) {
        //    PxShape* triggerShape = current.triggerShape;
        //    PxShape* otherShape = current.otherShape;

        //    const PxFilterData& filterData0 = triggerShape->getSimulationFilterData();
        //    const PxFilterData& filterData1 = otherShape->getSimulationFilterData();

        //    //bool isVehicle_IceZoneOut  =  (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceOut) ||
        //    //                                (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceOut);
        //    //
        //    //if (isVehicle_IceZoneOut && VehicleManager::GetInstance().GetVehicle()->IsOnIce()) {
        //    //    VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable();
        //    //}
        //    bool isVehicle_IceZoneIn = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceIn) ||
        //        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceIn);

        //    if (isVehicle_IceZoneIn && GetIceZoneTrigger() && wasTouchingIceZone) { //&& VehicleManager::GetInstance().GetVehicle()->IsOnIce()
        //        SetIceZoneTrigger(false);

        //        VehicleManager::GetInstance().GetVehicle()->UpdateMaterialFrictionTable(false);
        //        wasTouchingIceZone = false;
        //    }
        //}

    //}

}

void HandleContact::onTriggerMysterieBox(PxShape* triggerShape) {
    const int nbRandom = std::rand() % 100;

    if (nbRandom > 100/*PROBA_BOOST*/) { VehicleManager::GetInstance().GetVehicle()->SetIsTakingBoost(true); }
    else {
        AudioManager::GetInstance().PlayEvent("event:/ContactSounds/Malus");

        const int nbRandomMalus = std::rand() % 100;

        // -- Else if pour le moment peut changer -- //

        if (nbRandomMalus < 33) {
			BonusMalusManager::GetInstance().resize();
        }
        else if (nbRandomMalus < 66) {
            BonusMalusManager::GetInstance().colorEffect();
        }
        else if (nbRandomMalus < 101) {
			BonusMalusManager::GetInstance().pixelisation();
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

        bool isVehicle_PolarBear = (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePolarBear) ||
                                   (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePolarBear);

        if (isVehicle_DeadZone && deadZoneContact)    { onContactDeadZone(pairs, indicePair); }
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

void HandleContact::onTriggerIceZone(const PxTriggerPair* pairs, PxU32 indicePair) {
    const PxTriggerPair& pair = pairs[indicePair];

    //if () {}
    //if (pair.status == PxPairFlag::eNOTIFY_TOUCH_FOUND) {
    //    // C'est le premier contact du trigger, vous pouvez modifier les propriétés des matériaux
    //    VehicleManager::GetInstance().GetVehicle()->SetMaterialFrictionTable(true);
    //}
    //else if (pair.status == PxPairFlag::eNOTIFY_TOUCH_LOST) {
    //    // Perte du contact du trigger, vous pouvez revenir aux paramètres par défaut
    //    VehicleManager::GetInstance().GetVehicle()->SetMaterialFrictionTable(false);
    //}
    //else {
    //    // Ignorer tous les autres contacts (ceux qui ne sont ni le premier ni le dernier)
    //    // Cela empêche PhysX d'appliquer des forces physiques sur ces contacts
    //    //PxContactPair& mutablePair = const_cast<PxContactPair&>(pair); // Faire une copie modifiable
    //    //mutablePair.setFlags(PxPairFlag::eIGNORE_PAIR);  // Ignorer cette paire de contacts
    //}

}