#include "stdafx.h"
#include "Planet.h"

#include "DispositifD3D11.h"
#include "Bloc.h"
#include "Constantes.h"
#include "MoteurWindows.h"

#include <memory>

Planet::Planet() {
	{
		// ============================================ Init center de gravité
		
		// Création du mesh
		DispositifD3D11* pDispositif = MoteurWindows::GetInstance().GetDispositif();
		std::unique_ptr<Objet3D> pMeshCentreGravite = std::make_unique<Bloc>(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, pDispositif);
		
		// Création de l'objet PhysX
		PxRigidDynamic* pPhysXGravityCenter = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(INIT_TRANSFORM_PLANET);
		if (pPhysXGravityCenter) {
			pPhysXGravityCenter->setMass(MASS_GRAVITY_CENTER);
			PxShape* pShapeCentreGravite = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER)), *PhysXManager::GetInstance().GetMaterial());
			if (pShapeCentreGravite) {
				PxFilterData gravityCenterFilterData;
				gravityCenterFilterData.word0 = STypeObject::eGravityCenter;
				pShapeCentreGravite->setSimulationFilterData(gravityCenterFilterData);
				pPhysXGravityCenter->attachShape(*pShapeCentreGravite);
				pShapeCentreGravite->release();
			}
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXGravityCenter);
		}

		// Création du GameObject
		pGravityCenter = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter);
	}
}