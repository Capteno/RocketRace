#include "stdafx.h"
#include "Biome.h"

void Biome::AddInvTrigger(PhysXStaticObject* _trigger) { 
	if (_trigger != nullptr) {
		invTriggers.push_back(_trigger);
	}
}

void Biome::AddVisTrigger(StaticMeshObject* _trigger) {
	if (_trigger != nullptr) {
		visTriggers.push_back(_trigger);
	}
}

/* void Biome::AddAnimal(Animal* _animal) {
	if(_animal != nullptr){
		animals.push_back(_animal); 
	}
} */

void Biome::AddCollider(StaticMeshObject* _collider) { 
	if (_collider != nullptr) {
		colliders.push_back(_collider);
	}
}

void Biome::AddBackSet(DirectXMeshObject* _backSet) {
	if (_backSet != nullptr) {
		backSets.push_back(_backSet);
	}
}