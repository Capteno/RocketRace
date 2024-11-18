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

                bool b = false;

                PxVec3 cameraPosition;
                if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { cameraPosition = CameraManager::GetInstance().GetThirdPersonCamera()->GetRigidDynamic()->getGlobalPose().p; }
                else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { cameraPosition = CameraManager::GetInstance().GetBackCamera()->GetRigidDynamic()->getGlobalPose().p; }

                //PxVec3 C0 = contactPoints[0].position;
                //PxVec3 C1 = contactPoints[1].position;
                //PxVec3 C2 = contactPoints[2].position;
                //PxVec3 C3 = contactPoints[3].position;

                //// Calcul du vecteur normal du plan défini par C0, C1 et C2
                //PxVec3 v1 = C1 - C0;
                //PxVec3 v2 = C2 - C0;
                //PxVec3 normal = v1.cross(v2);
                //normal.normalize(); // Assurez-vous que la normale est unitaire

                //// Calcul d'un vecteur de C0 à la position de la caméra
                //PxVec3 cameraVector = cameraPosition - C0;

                //// Produit scalaire entre la normale et le vecteur de la caméra
                //float dotProduct = normal.dot(cameraVector);

                //// Si le produit scalaire est positif, la caméra est du côté de la normale, sinon de l'autre côté
                //b = (dotProduct > 0);

                if (!b) {

                    PxVec3 contactCenter = PxVec3(0.0f), normalMean = PxVec3(0.0f);
                    for (int indiceContact = 0; indiceContact < contactCount; ++indiceContact) { // Calcul du centre des points de contacts et du vecteur normal moyen
                        contactCenter += contactPoints[indiceContact].position / static_cast<float>(contactCount);
                        normalMean += contactPoints[indiceContact].normal / static_cast<float>(contactCount);
                    }

                    contactCenter = contactCenter + normalMean.getNormalized() * 0.1f;

                    PxVec3 centerContactToCam = (cameraPosition - contactCenter).getNormalized();
                    PxVec3 camToVehicule = (vehiclePosition - cameraPosition).getNormalized();

                    float dotProduct = centerContactToCam.dot(camToVehicule);

                    // Seuil de tolérance pour juger si l'angle entre les deux est petit (par exemple, 0.5 pour un angle d'environ 60° ou moins)
                    bool sameGeneralDirection = (dotProduct > 0.5f);

                    if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) { CameraManager::GetInstance().SetUpdatedThirdCamPose(contactCenter); } // Si le joueur est sur la 3ème personne cam
                    else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) { CameraManager::GetInstance().SetUpdatedBackCamPose(contactCenter); }     // Si le joueur est sur la back cam
                }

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