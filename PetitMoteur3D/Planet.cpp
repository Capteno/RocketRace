#include "stdafx.h"
#include "Planet.h"

#include "Bloc.h"
#include "Constantes.h"
#include "PlanetManager.h"

void Planet::InitPlanet() {
	PlanetManager::GetInstance().InitAllObjects();
}