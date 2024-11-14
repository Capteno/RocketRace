#include "stdafx.h"
#include "Planet.h"

#include "Box.h"
#include "Constantes.h"
#include "PlanetManager.h"

void Planet::InitPlanet() {
	PlanetManager::GetInstance().InitAllObjects();
}