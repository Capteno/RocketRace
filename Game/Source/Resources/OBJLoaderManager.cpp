#include "stdafx.h"
#include "Resources/OBJLoaderManager.h"

#include "Resources/OBJLoader.h"
#include "Utils/util.h"

#include <memory>

namespace RocketRace
{
	void OBJLoaderManager::InitLoaders() {

		// ========== BOOST ========== //
		loaderBoost = std::make_unique<OBJLoader>();
		loaderBoost->Load(LoadParams{ "bolt.obj", DataPath("Models/Global/Utils/") });

		// ========== MALUS ========== //
		loaderMalus = std::make_unique<OBJLoader>();
		loaderMalus->Load(LoadParams{ "malus.obj", DataPath("Models/Global/Utils/") });

		// =======================================================================================================//
		// ========================================= BIOME CHAUD =================================================//
		// =======================================================================================================//

		// ========== ARBRE 1 BIOME CHAUD ========== //
		loaderBiomeWarmTree1 = std::make_unique<OBJLoader>();
		loaderBiomeWarmTree1->Load(LoadParams{ "BiomeChaud_Arbre1.obj", DataPath("Models/BiomeChaud/Arbres/") });

		// ========== ARBRE 2 BIOME CHAUD ========== //
		loaderBiomeWarmTree2 = std::make_unique<OBJLoader>();
		loaderBiomeWarmTree2->Load(LoadParams{ "BiomeChaud_Arbre2.obj", DataPath("Models/BiomeChaud/Arbres/") });

		// ========== ARBRE 2 BIOME CHAUD ========== //
		loaderBiomeWarmGrass = std::make_unique<OBJLoader>();
		loaderBiomeWarmGrass->Load(LoadParams{ "BiomeChaud_Herbe.obj", DataPath("Models/BiomeChaud/Arbres/") });

		// ========== BARRIERE BIOME CHAUD ========== //
		loaderBiomeWarmBarrier = std::make_unique<OBJLoader>();
		loaderBiomeWarmBarrier->Load(LoadParams{ "BiomeChaud_Barriere.obj", DataPath("Models/BiomeChaud/Props/") });

		// ========== BALLOTS BIOME CHAUD ========== //
		loaderBiomeWarmBale = std::make_unique<OBJLoader>();
		loaderBiomeWarmBale->Load(LoadParams{ "BiomeChaud_Ballot.obj", DataPath("Models/BiomeChaud/Props/") });

		// ========== VACHE BIOME CHAUD ========== //
		loaderBiomeWarmCow = std::make_unique<OBJLoader>();
		loaderBiomeWarmCow->Load(LoadParams{ "BiomeChaud_Vache.obj", DataPath("Models/BiomeChaud/Animaux/") });

		// ========== MAISON 1 BIOME CHAUD ========== //
		loaderBiomeWarmHouse = std::make_unique<OBJLoader>();
		loaderBiomeWarmHouse->Load(LoadParams{ "BiomeChaud_Maison.obj", DataPath("Models/BiomeChaud/Buildings/") });

		// ========== MAISON 2 BIOME CHAUD ========== //
		loaderBiomeWarmHouse2 = std::make_unique<OBJLoader>();
		loaderBiomeWarmHouse2->Load(LoadParams{ "BiomeChaud_Maison2.obj", DataPath("Models/BiomeChaud/Buildings/") });

		// ========== STORE BIOME CHAUD ========== //
		loaderBiomeWarmStore = std::make_unique<OBJLoader>();
		loaderBiomeWarmStore->Load(LoadParams{ "BiomeChaud_Store.obj", DataPath("Models/BiomeChaud/Buildings/") });

		// =======================================================================================================//
		// ========================================= BIOME FROID =================================================//
		// =======================================================================================================//

		// ========== SAPIN BIOME FROID ========== //
		//loaderBiomeColdFir = std::make_unique<OBJLoader>();
		loaderBiomeColdFir = std::make_unique<OBJLoader>();
		loaderBiomeColdFir->Load(LoadParams{ "BiomeFroid_Sapin.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE SANS FEUILLES BIOME FROID ========== //
		loaderBiomeColdTreeLeafless = std::make_unique<OBJLoader>();
		loaderBiomeColdTreeLeafless->Load(LoadParams{ "BiomeFroid_ArbreSansFeuilles.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE SPRUCE BIOME FROID ========== //
		loaderBiomeColdTreeSpruce = std::make_unique<OBJLoader>();
		loaderBiomeColdTreeSpruce->Load(LoadParams{ "BiomeFroid_Spruce.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 1 BIOME FROID ========== //
		loaderBiomeColdTree1 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree1->Load(LoadParams{ "BiomeFroid_Arbre1.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 2 BIOME FROID ========== //
		loaderBiomeColdTree2 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree2->Load(LoadParams{ "BiomeFroid_Arbre2.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 3 BIOME FROID ========== //
		loaderBiomeColdTree3 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree3->Load(LoadParams{ "BiomeFroid_Arbre3.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 4 BIOME FROID ========== //
		loaderBiomeColdTree4 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree4->Load(LoadParams{ "BiomeFroid_Arbre4.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 5 BIOME FROID ========== //
		loaderBiomeColdTree5 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree5->Load(LoadParams{ "BiomeFroid_Arbre5.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 6 BIOME FROID ========== //
		loaderBiomeColdTree6 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree6->Load(LoadParams{ "BiomeFroid_Arbre6.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 7 BIOME FROID ========== //
		loaderBiomeColdTree7 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree7->Load(LoadParams{ "BiomeFroid_Arbre7.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 8 BIOME FROID ========== //
		loaderBiomeColdTree8 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree8->Load(LoadParams{ "BiomeFroid_Arbre8.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 9 BIOME FROID ========== //
		loaderBiomeColdTree9 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree9->Load(LoadParams{ "BiomeFroid_Arbre9.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 10 BIOME FROID ========== //
		loaderBiomeColdTree10 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree10->Load(LoadParams{ "BiomeFroid_Arbre10.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 11 BIOME FROID ========== //
		loaderBiomeColdTree11 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree11->Load(LoadParams{ "BiomeFroid_Arbre11.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 12 BIOME FROID ========== //
		loaderBiomeColdTree12 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree12->Load(LoadParams{ "BiomeFroid_Arbre12.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 13 BIOME FROID ========== //
		loaderBiomeColdTree13 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree13->Load(LoadParams{ "BiomeFroid_Arbre13.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 14 BIOME FROID ========== //
		loaderBiomeColdTree14 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree14->Load(LoadParams{ "BiomeFroid_Arbre14.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 15 BIOME FROID ========== //
		loaderBiomeColdTree15 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree15->Load(LoadParams{ "BiomeFroid_Arbre15.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE 16 BIOME FROID ========== //
		loaderBiomeColdTree16 = std::make_unique<OBJLoader>();
		loaderBiomeColdTree16->Load(LoadParams{ "BiomeFroid_Arbre16.obj", DataPath("Models/BiomeFroid/Arbres/") });

		// ========== ARBRE NOEL BIOME FROID ========== //
		loaderBiomeColdTreeChristmas = std::make_unique<OBJLoader>();
		loaderBiomeColdTreeChristmas->Load(LoadParams{ "BiomeFroid_ArbreNoel.obj", DataPath("Models/BiomeFroid/Props/") });

		// ========== HOUSE BIOME FROID ========== //
		loaderBiomeColdHouse = std::make_unique<OBJLoader>();
		loaderBiomeColdHouse->Load(LoadParams{ "BiomeFroid_House.obj", DataPath("Models/BiomeFroid/Maison/") });

		// ========== IGLOO BIOME FROID ========== //
		loaderBiomeColdIgloo = std::make_unique<OBJLoader>();
		loaderBiomeColdIgloo->Load(LoadParams{ "BiomeFroid_Igloo.obj", DataPath("Models/BiomeFroid/Maison/") });

		// ========== CASTLE BIOME FROID ========== //
		loaderBiomeColdCastle = std::make_unique<OBJLoader>();
		loaderBiomeColdCastle->Load(LoadParams{ "BiomeFroid_Chateau.obj", DataPath("Models/BiomeFroid/Maison/") });

		// ========== TOUR 1 BIOME FROID ========== //
		loaderBiomeColdTower1 = std::make_unique<OBJLoader>();
		loaderBiomeColdTower1->Load(LoadParams{ "BiomeFroid_Tour1.obj", DataPath("Models/BiomeFroid/Murs/") });

		// ========== TOUR 2 BIOME FROID ========== //
		loaderBiomeColdTower2 = std::make_unique<OBJLoader>();
		loaderBiomeColdTower2->Load(LoadParams{ "BiomeFroid_Tour2.obj", DataPath("Models/BiomeFroid/Murs/") });

		// ========== TOUR 3 BIOME FROID ========== //
		loaderBiomeColdTower3 = std::make_unique<OBJLoader>();
		loaderBiomeColdTower3->Load(LoadParams{ "BiomeFroid_Tour3.obj", DataPath("Models/BiomeFroid/Murs/") });

		// ========== MUR 1 BIOME FROID ========== //
		loaderBiomeColdWall1 = std::make_unique<OBJLoader>();
		loaderBiomeColdWall1->Load(LoadParams{ "BiomeFroid_Mur1.obj", DataPath("Models/BiomeFroid/Murs/") });

		// ========== MUR 2 BIOME FROID ========== //
		loaderBiomeColdWall2 = std::make_unique<OBJLoader>();
		loaderBiomeColdWall2->Load(LoadParams{ "BiomeFroid_Mur2.obj", DataPath("Models/BiomeFroid/Murs/") });

		// ========== MUR 3 BIOME FROID ========== //
		loaderBiomeColdWall3 = std::make_unique<OBJLoader>();
		loaderBiomeColdWall3->Load(LoadParams{ "BiomeFroid_Mur3.obj", DataPath("Models/BiomeFroid/Murs/") });

		// ========== MUR 4 BIOME FROID ========== //
		loaderBiomeColdWall4 = std::make_unique<OBJLoader>();
		loaderBiomeColdWall4->Load(LoadParams{ "BiomeFroid_Mur4.obj", DataPath("Models/BiomeFroid/Murs/") });

		// ========== MUR 5 BIOME FROID ========== //
		loaderBiomeColdWall5 = std::make_unique<OBJLoader>();
		loaderBiomeColdWall5->Load(LoadParams{ "BiomeFroid_Mur5.obj", DataPath("Models/BiomeFroid/Murs/") });

		// ========== PENGUIN BIOME FROID ========= //
		loaderBiomeColdPenguin = std::make_unique<OBJLoader>();
		loaderBiomeColdPenguin->Load(LoadParams{ "BiomeFroid_Penguin.obj", DataPath("Models/BiomeFroid/Animaux/") });

		// ========== PENGUIN WITH HAT BIOME FROID ========= //
		loaderBiomeColdPenguinWithHat = std::make_unique<OBJLoader>();
		loaderBiomeColdPenguinWithHat->Load(LoadParams{ "BiomeFroid_PenguinWithHat.obj", DataPath("Models/BiomeFroid/Animaux/") });

		// ========== POLAR BEAR BIOME FROID ========= //
		loaderBiomeColdPolarBear = std::make_unique<OBJLoader>();
		loaderBiomeColdPolarBear->Load(LoadParams{ "BiomeFroid_PolarBear.obj", DataPath("Models/BiomeFroid/Animaux/") });

		// ========== BARRIERE BIOME FROID ========= //
		loaderBiomeColdBarrier = std::make_unique<OBJLoader>();
		loaderBiomeColdBarrier->Load(LoadParams{ "BiomeFroid_Barriere.obj", DataPath("Models/BiomeFroid/Travaux/") });

		// ========== PETIT CONE BIOME FROID ========= //
		loaderBiomeColdSmallCone = std::make_unique<OBJLoader>();
		loaderBiomeColdSmallCone->Load(LoadParams{ "BiomeFroid_PetitCone.obj", DataPath("Models/BiomeFroid/Travaux/") });

		// ========== GRAND CONE BIOME FROID ========= //
		loaderBiomeColdBigCone = std::make_unique<OBJLoader>();
		loaderBiomeColdBigCone->Load(LoadParams{ "BiomeFroid_GrandCone.obj", DataPath("Models/BiomeFroid/Travaux/") });

		// ========== SNOWMAN BIOME FROID ========= //
		loaderBiomeColdSnowman = std::make_unique<OBJLoader>();
		loaderBiomeColdSnowman->Load(LoadParams{ "BiomeFroid_Snowman.obj", DataPath("Models/BiomeFroid/Props/") });

		// ========== GIFT BIOME FROID ========= //
		loaderBiomeColdGift = std::make_unique<OBJLoader>();
		loaderBiomeColdGift->Load(LoadParams{ "BiomeFroid_Gift.obj", DataPath("Models/BiomeFroid/Props/") });

		forestLoaders.push_back(GetLoaderBiomeColdFir());
		forestLoaders.push_back(GetLoaderBiomeColdTreeLeafless());
		forestLoaders.push_back(GetLoaderBiomeColdTreeSpruce());
		forestLoaders.push_back(GetLoaderBiomeColdTree1());
		forestLoaders.push_back(GetLoaderBiomeColdTree2());
		forestLoaders.push_back(GetLoaderBiomeColdTree3());
		forestLoaders.push_back(GetLoaderBiomeColdTree4());
		forestLoaders.push_back(GetLoaderBiomeColdTree5());
		forestLoaders.push_back(GetLoaderBiomeColdTree6());
		forestLoaders.push_back(GetLoaderBiomeColdTree7());
		forestLoaders.push_back(GetLoaderBiomeColdTree8());
		forestLoaders.push_back(GetLoaderBiomeColdTree9());
		forestLoaders.push_back(GetLoaderBiomeColdTree10());
		forestLoaders.push_back(GetLoaderBiomeColdTree11());
		forestLoaders.push_back(GetLoaderBiomeColdTree12());
		forestLoaders.push_back(GetLoaderBiomeColdTree13());
		forestLoaders.push_back(GetLoaderBiomeColdTree14());
		forestLoaders.push_back(GetLoaderBiomeColdTree15());
		forestLoaders.push_back(GetLoaderBiomeColdTree16());

		treeLoaders.push_back(GetLoaderBiomeColdTree1());
		treeLoaders.push_back(GetLoaderBiomeColdTree5());
		treeLoaders.push_back(GetLoaderBiomeColdTree6());
		treeLoaders.push_back(GetLoaderBiomeColdTree7());
	}
} // namespace RocketRace
