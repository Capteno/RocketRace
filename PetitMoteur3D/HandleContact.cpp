#include "stdafx.h"
#include "HandleContact.h"

#include "CameraManager.h"
#include "InputManager.h"
#include "MoteurWindows.h"

void HandleContact::onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs) {

};

void HandleContact::onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs) {
    const PxVec3 vehiclePosition = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;

    for (PxU32 indicePair = 0; indicePair < nbPairs; ++indicePair) {
        const PxContactPair& cp = pairs[indicePair];

        if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) { // Si c'est un contact avec le body
            PxContactPairPoint contactPoints[16];
            const PxU32 contactCount = cp.extractContacts(contactPoints, 16);

            if (contactCount > 0) {
                PxVec3 cameraPosition;
                if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { cameraPosition = CameraManager::GetInstance().GetThirdPersonCamera()->GetRigidDynamic()->getGlobalPose().p; }
                else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { cameraPosition = CameraManager::GetInstance().GetBackCamera()->GetRigidDynamic()->getGlobalPose().p; }

                PxVec3 contactCenter = PxVec3(0.0f), normalMean = PxVec3(0.0f);
                for (int indiceContact = 0; indiceContact < contactCount; ++indiceContact) { // Calcul du centre des points de contacts et 
                    contactCenter += contactPoints[indiceContact].position / static_cast<float>(contactCount); 
                    normalMean += contactPoints[indiceContact].normal / static_cast<float>(contactCount);
                } 

                contactCenter = contactCenter + normalMean.getNormalized() * 0.1f;

                if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { CameraManager::GetInstance().SetUpdatedThirdCamPose(contactCenter); } // Si le joueur est sur la 3ème personne cam
                else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { CameraManager::GetInstance().SetUpdatedBackCamPose(contactCenter); }     // Si le joueur est sur la back cam

                // === AUTRE METHODE QUI MARCHE BIEN MAIS AVEC BACK CULLING === //
                // 
                // const float  distContactCenterVehicule = (contactCenter - vehiclePosition).magnitude() - 0.25f; // Calcul de la distance entre le centre de contact et le véhicule avec une petite marge
                // 
                //if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { CameraManager::GetInstance().SetUpdatedThirdCamPose(vehiclePosition + distContactCenterVehicule * vehiculeToCameraNormalized); } // Si le joueur est sur la 3ème personne cam
                //else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { CameraManager::GetInstance().SetUpdatedBackCamPose(vehiclePosition + distContactCenterVehicule * vehiculeToCameraNormalized); }     // Si le joueur est sur la back cam
            }
            if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { CameraManager::GetInstance().SetStateContactThirdCam(true); }    // Si le joueur est sur la 3ème personne cam
            else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) {CameraManager::GetInstance().SetStateContactBackCam(true); }         // Si le joueur est sur la back cam
        }
        if (cp.events & PxPairFlag::eNOTIFY_TOUCH_LOST) {           // Si on perdu le contact avec le body
            if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { CameraManager::GetInstance().SetStateContactThirdCam(false); }   // Si le joueur est sur la 3ème personne cam
            else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { CameraManager::GetInstance().SetStateContactBackCam(false); }       // Si le joueur est sur la back cam
        }
        if (InputManager::GetInstance()->ToucheRelachee(DIK_B)) {   // Si on passe en caméra troisième personne
            if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { CameraManager::GetInstance().SetStateContactBackCam(false); }             // Si le joueur est sur la back cam
        } 
        if (InputManager::GetInstance()->ToucheAppuyee(DIK_B)) {    // Si on passe en caméra première personne
            if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { CameraManager::GetInstance().SetStateContactThirdCam(false); }   // Si le joueur est sur la 3ème personne cam
        }
    }
}