#include "stdafx.h"
#include "HandleContact.h"

#include "CameraManager.h"
#include "MoteurWindows.h"

void HandleContact::onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs) {

};

void HandleContact::onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs) {
    const PxVec3 vehiclePosition = PhysXManager::GetInstance().GetVehicleObject()->GetRigidDynamic()->getGlobalPose().p;
    const PxVec3 cameraPosition = CameraManager::GetInstance().GetThirdPersonCamera()->GetRigidDynamic()->getGlobalPose().p;

    for (PxU32 indicePair = 0; indicePair < nbPairs; ++indicePair) {
        const PxContactPair& cp = pairs[indicePair];

        if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND || cp.events & PxPairFlag::eNOTIFY_TOUCH_PERSISTS) { // Si c'est un contact avec le body
            PxContactPairPoint contactPoints[16];
            const PxU32 contactCount = cp.extractContacts(contactPoints, 16);

            if (contactCount > 0) {
                PxVec3 contactCenter = PxVec3(0.0f);
                for (int indiceContact = 0; indiceContact < contactCount; ++indiceContact) { contactCenter += contactPoints[indiceContact].position / static_cast<float>(contactCount); } // Calcul du centre des points de contacts

                const float  distContactCenterVehicule = (contactCenter - vehiclePosition).magnitude() - 0.25f; // Calcul de la distance entre le centre de contact et le véhicule avec une petite marge
                const PxVec3 vehiculeToCameraNormalized = (cameraPosition - vehiclePosition).getNormalized();   // Calcul du vecteur directeur entre le véhicule et la caméra

                CameraManager::GetInstance().SetUpdatedThirdCamPose(vehiclePosition + distContactCenterVehicule * vehiculeToCameraNormalized);
            }
            CameraManager::GetInstance().SetStateContactThirdCam(true);
        }
        if (cp.events & PxPairFlag::eNOTIFY_TOUCH_LOST) { CameraManager::GetInstance().SetStateContactThirdCam(false); } // Si on perdu le contact avec le body
    }
}