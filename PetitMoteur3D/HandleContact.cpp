#include "stdafx.h"
#include "HandleContact.h"

#include "CameraManager.h"
#include "PlanetManager.h"
#include "InputManager.h"
#include "VehicleManager.h"
#include "PostFXManager.h"

#include "Vache.h"
#include "MoteurWindows.h"

// ==================================================================================================================================================== //
// ================================================================= ON CONTACT MODIFY ================================================================ //
// ==================================================================================================================================================== //

void HandleContact::onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs) {
    for (PxU32 i = 0; i < nbPairs; ++i) {

        const PxShape* shape0       = pairs[i].shape[0];
        const PxShape* shape1       = pairs[i].shape[1];
        PxFilterData filterData0    = shape0->getSimulationFilterData();
        PxFilterData filterData1    = shape1->getSimulationFilterData();

        bool isVehicle_Vache        =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eVache) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eVache);

        if (isVehicle_Vache) {
            onContactModifyCow(shape0, shape1);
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
                Vache* vache = static_cast<Vache*>(actor1->userData);
                if (vache) { vache->SetIsHit(true); }
            }
        }
    }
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

        std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
        logFile << "TRIGGER detected : "
            << "filterData0.word0 = " << filterData0.word0 << " | "
            << "filterData1.word0 = " << filterData1.word0 << "\n";
        logFile.close();

        bool isVehicle_TriggChgBio  =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerChangingBiome) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerChangingBiome);

        bool isVehicule_Boost       =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerBoost) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerBoost);

        bool isVehicule_MysterieBox =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerMysterieBox) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerMysterieBox);

        bool isVehicle_Storm        =   (filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggerStorm) ||
                                        (filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggerStorm);

        if (isVehicle_TriggChgBio) {
            PlanetManager::GetInstance().SetIsChangingBiome(true);
        }
        if (isVehicule_Boost) {
            VehicleManager::GetInstance().SetIsTakingBoost(true);
            PlanetManager::GetInstance().GetCurrentBiome()->RemoveVisTrigger(triggerShape->getActor()->userData);   // Suppression de l'acteur dans le vector du biome
        }
        if (isVehicule_MysterieBox) {
            onTriggerMysterieBox(triggerShape);
        }
        if (isVehicle_Storm && stormContact) {
            MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
            Chronometer::GetInstance().Pause();
        }
    }
}

void HandleContact::onTriggerMysterieBox(PxShape* triggerShape) {
    const int nbRandom = std::rand() % 100;

    if (nbRandom > PROBA_BOOST) { VehicleManager::GetInstance().SetIsTakingBoost(true); }
    else {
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

        if      (isCamera_HardObject)   { onContactCameraHardObject(pairs, indicePair); }
        else if (isVehicle_DeadZone && deadZoneContact)    { onContactDeadZone(pairs, indicePair); }
    }
}

void HandleContact::onContactDeadZone(const PxContactPair* pairs, PxU32 indicePair) {
    const PxContactPair& pair = pairs[indicePair];
    if (pair.flags & PxContactPairFlag::eACTOR_PAIR_HAS_FIRST_TOUCH) {
        MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
        Chronometer::GetInstance().Pause();
    }
}

void HandleContact::onContactCameraHardObject(const PxContactPair* pairs, PxU32 indicePair) {
    const PxContactPair& cp = pairs[indicePair];

    if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) { // Si c'est un contact avec le body
        PxContactPairPoint contactPoints[16];
        const PxU32 contactCount = cp.extractContacts(contactPoints, 5);

        if (contactCount > 0) {
            //PxVec3 cameraPosition;
            //if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { cameraPosition = CameraManager::GetInstance().GetThirdPersonCamera()->GetRigidDynamic()->getGlobalPose().p; }
            //else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { cameraPosition = CameraManager::GetInstance().GetBackCamera()->GetRigidDynamic()->getGlobalPose().p; }

            PxVec3 contactMean = PxVec3(0.0f), normaleMean = PxVec3(0.0f);
            for (int indiceContact = 0; indiceContact < contactCount; ++indiceContact) {    // Calcul du centre des points de contacts et du vecteur normale moyen
                contactMean += contactPoints[indiceContact].position / static_cast<float>(contactCount);
                normaleMean     += contactPoints[indiceContact].normal   / static_cast<float>(contactCount);
            }

            const PxVec3 newPositionCamera = contactMean + normaleMean.getNormalized() * 0.1f;

            if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) {  // Si le joueur est sur la 3ème personne cam
                CameraManager::GetInstance().SetUpdatedThirdCamPose(newPositionCamera); 
            }    
            else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) {     // Si le joueur est sur la back cam    
                CameraManager::GetInstance().SetUpdatedBackCamPose(newPositionCamera); 
            }                  
        }

        if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) {      // Si le joueur est sur la 3ème personne cam
            CameraManager::GetInstance().SetStateContactThirdCam(true); 
        }                    
        else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) {         // Si le joueur est sur la back cam
            CameraManager::GetInstance().SetStateContactBackCam(true); 
        }                        
    }

    if (cp.events & PxPairFlag::eNOTIFY_TOUCH_LOST) {           // Si on a perdu le contact avec le body
        if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { CameraManager::GetInstance().SetStateContactThirdCam(false); }                   // Si le joueur est sur la 3ème personne cam
        else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { CameraManager::GetInstance().SetStateContactBackCam(false); }                       // Si le joueur est sur la back cam
    }

    if (InputManager::GetInstance()->ToucheRelachee(DIK_B)) {   // Si on passe en caméra troisième personne
        if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { CameraManager::GetInstance().SetStateContactBackCam(false); }                            // Si le joueur est sur la back cam
    }

    if (InputManager::GetInstance()->ToucheAppuyee(DIK_B)) {    // Si on passe en caméra première personne
        if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { CameraManager::GetInstance().SetStateContactThirdCam(false); }                   // Si le joueur est sur la 3ème personne cam
    }
}