#include "stdafx.h"
#include "HandleContact.h"

#include "CameraManager.h"

void HandleContact::onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs) {

};
void HandleContact::onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs) {
    // Récupérer la position actuelle du véhicule et de la caméra
    PxVec3 vehiclePosition = PhysXManager::GetInstance().GetVehicleObject()->GetRigidDynamic()->getGlobalPose().p;
    PxVec3 cameraPosition = CameraManager::GetInstance().GetThirdPersonCamera()->GetRigidDynamic()->getGlobalPose().p;

    for (PxU32 i = 0; i < nbPairs; i++) {
        const PxContactPair& cp = pairs[i];

        if (cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND) {
            PxContactPairPoint contactPoints[16];
            PxU32 contactCount = cp.extractContacts(contactPoints, 16);

            if (contactCount > 0) {

                PxVec3 contactPosition = contactPoints[0].position;
                CameraManager::GetInstance().SetUpdatedThirdCamPose(contactPosition);
            }

            CameraManager::GetInstance().SetStateContactThirdCam(true);
        }

        if (cp.events & PxPairFlag::eNOTIFY_TOUCH_LOST) {
            CameraManager::GetInstance().SetStateContactThirdCam(false);
        }
    }
}

