#pragma once

#include "Resources/OBJLoader.h"

#include <memory>
#include <vector>

namespace RocketRace
{
	class OBJLoaderManager
	{
	private:
		OBJLoaderManager() = default;
		~OBJLoaderManager() = default;

		OBJLoaderManager(const OBJLoaderManager&) = delete;
		OBJLoaderManager& operator=(const OBJLoaderManager&) = delete;

		std::unique_ptr<OBJLoader> loaderBoost;
		std::unique_ptr<OBJLoader> loaderMalus;

		std::unique_ptr<OBJLoader> loaderBiomeWarmTree1;
		std::unique_ptr<OBJLoader> loaderBiomeWarmTree2;
		std::unique_ptr<OBJLoader> loaderBiomeWarmGrass;

		std::unique_ptr<OBJLoader> loaderBiomeWarmBarrier;
		std::unique_ptr<OBJLoader> loaderBiomeWarmBale;
		std::unique_ptr<OBJLoader> loaderBiomeWarmCow;

		std::unique_ptr<OBJLoader> loaderBiomeWarmHouse;
		std::unique_ptr<OBJLoader> loaderBiomeWarmHouse2;
		std::unique_ptr<OBJLoader> loaderBiomeWarmStore;

		std::unique_ptr<OBJLoader> loaderBiomeColdFir;
		std::unique_ptr<OBJLoader> loaderBiomeColdTreeLeafless;
		std::unique_ptr<OBJLoader> loaderBiomeColdTreeSpruce;

		std::unique_ptr<OBJLoader> loaderBiomeColdTree1;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree2;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree3;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree4;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree5;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree6;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree7;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree8;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree9;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree10;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree11;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree12;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree13;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree14;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree15;
		std::unique_ptr<OBJLoader> loaderBiomeColdTree16;
		std::unique_ptr<OBJLoader> loaderBiomeColdTreeChristmas;

		std::unique_ptr<OBJLoader> loaderBiomeColdHouse; 
		std::unique_ptr<OBJLoader> loaderBiomeColdIgloo;
		std::unique_ptr<OBJLoader> loaderBiomeColdCastle;
		std::unique_ptr<OBJLoader> loaderBiomeColdTower1;
		std::unique_ptr<OBJLoader> loaderBiomeColdTower2;
		std::unique_ptr<OBJLoader> loaderBiomeColdTower3;
		std::unique_ptr<OBJLoader> loaderBiomeColdWall1;
		std::unique_ptr<OBJLoader> loaderBiomeColdWall2;
		std::unique_ptr<OBJLoader> loaderBiomeColdWall3;
		std::unique_ptr<OBJLoader> loaderBiomeColdWall4;
		std::unique_ptr<OBJLoader> loaderBiomeColdWall5;

		std::unique_ptr<OBJLoader> loaderBiomeColdPenguin;
		std::unique_ptr<OBJLoader> loaderBiomeColdPenguinWithHat;
		std::unique_ptr<OBJLoader> loaderBiomeColdPolarBear;

		std::unique_ptr<OBJLoader> loaderBiomeColdBarrier;
		std::unique_ptr<OBJLoader> loaderBiomeColdSmallCone;
		std::unique_ptr<OBJLoader> loaderBiomeColdBigCone;

		std::unique_ptr<OBJLoader> loaderBiomeColdSnowman;
		std::unique_ptr<OBJLoader> loaderBiomeColdGift;

		std::vector<OBJLoader*> forestLoaders;
		std::vector<OBJLoader*> treeLoaders;

	public:
		static OBJLoaderManager& GetInstance() noexcept {
			static OBJLoaderManager instance;
			return instance;
		}

		void InitLoaders();

		OBJLoader* GetOBJLoaderBoost() noexcept { return loaderBoost.get(); }
		OBJLoader* GetOBJLoaderMalus() noexcept { return loaderMalus.get(); }

		OBJLoader* GetOBJLoaderBiomeWarmTree1()  noexcept { return loaderBiomeWarmTree1.get(); }
		OBJLoader* GetOBJLoaderBiomeWarmTree2()  noexcept { return loaderBiomeWarmTree2.get(); }
		OBJLoader* GetOBJLoaderBiomeWarmGrass()   noexcept { return loaderBiomeWarmGrass.get(); }

		OBJLoader* GetOBJLoaderBiomeWarmBarrier()    noexcept { return loaderBiomeWarmBarrier.get(); }
		OBJLoader* GetOBJLoaderBiomeWarmBale()      noexcept { return loaderBiomeWarmBale.get(); }
		OBJLoader* GetOBJLoaderBiomeWarmCow()         noexcept { return loaderBiomeWarmCow.get(); }

		OBJLoader* GetOBJLoaderBiomeWarmHouse()   noexcept { return loaderBiomeWarmHouse.get(); }
		OBJLoader* GetOBJLoaderBiomeWarmHouse2()  noexcept { return loaderBiomeWarmHouse2.get(); }
		OBJLoader* GetLoaderBiomeWarmStore()      noexcept { return loaderBiomeWarmStore.get(); }

		OBJLoader* GetLoaderBiomeColdFir() noexcept { return loaderBiomeColdFir.get(); }
		OBJLoader* GetLoaderBiomeColdTreeLeafless() noexcept { return loaderBiomeColdTreeLeafless.get(); }
		OBJLoader* GetLoaderBiomeColdTreeSpruce() noexcept { return loaderBiomeColdTreeSpruce.get(); }
		OBJLoader* GetLoaderBiomeColdTree1() noexcept { return loaderBiomeColdTree1.get(); }
		OBJLoader* GetLoaderBiomeColdTree2() noexcept { return loaderBiomeColdTree2.get(); }
		OBJLoader* GetLoaderBiomeColdTree3() noexcept { return loaderBiomeColdTree3.get(); }
		OBJLoader* GetLoaderBiomeColdTree4() noexcept { return loaderBiomeColdTree4.get(); }
		OBJLoader* GetLoaderBiomeColdTree5() noexcept { return loaderBiomeColdTree5.get(); }
		OBJLoader* GetLoaderBiomeColdTree6() noexcept { return loaderBiomeColdTree6.get(); }
		OBJLoader* GetLoaderBiomeColdTree7() noexcept { return loaderBiomeColdTree7.get(); }
		OBJLoader* GetLoaderBiomeColdTree8() noexcept { return loaderBiomeColdTree8.get(); }
		OBJLoader* GetLoaderBiomeColdTree9() noexcept { return loaderBiomeColdTree9.get(); }
		OBJLoader* GetLoaderBiomeColdTree10() noexcept { return loaderBiomeColdTree10.get(); }
		OBJLoader* GetLoaderBiomeColdTree11() noexcept { return loaderBiomeColdTree11.get(); }
		OBJLoader* GetLoaderBiomeColdTree12() noexcept { return loaderBiomeColdTree12.get(); }
		OBJLoader* GetLoaderBiomeColdTree13() noexcept { return loaderBiomeColdTree13.get(); }
		OBJLoader* GetLoaderBiomeColdTree14() noexcept { return loaderBiomeColdTree14.get(); }
		OBJLoader* GetLoaderBiomeColdTree15() noexcept { return loaderBiomeColdTree15.get(); }
		OBJLoader* GetLoaderBiomeColdTree16() noexcept { return loaderBiomeColdTree16.get(); }
		OBJLoader* GetLoaderBiomeColdTreeChristmas() noexcept { return loaderBiomeColdTreeChristmas.get(); }

		const std::vector<OBJLoader*>& GetForestLoaders() const noexcept { return forestLoaders; }
		const std::vector<OBJLoader*>& GetTreeLoaders() const noexcept { return treeLoaders; }

		OBJLoader* GetOBJLoaderBiomeColdHouse() noexcept { return loaderBiomeColdHouse.get(); }
		OBJLoader* GetOBJLoaderBiomeColdIgloo() noexcept { return loaderBiomeColdIgloo.get(); }
		OBJLoader* GetOBJLoaderBiomeColdCastle() noexcept { return loaderBiomeColdCastle.get(); }

		OBJLoader* GetOBJLoaderBiomeColdTower1() noexcept { return loaderBiomeColdTower1.get(); }
		OBJLoader* GetOBJLoaderBiomeColdTower2() noexcept { return loaderBiomeColdTower2.get(); }
		OBJLoader* GetOBJLoaderBiomeColdTower3() noexcept { return loaderBiomeColdTower3.get(); }
		OBJLoader* GetOBJLoaderBiomeColdWall1() noexcept { return loaderBiomeColdWall1.get(); }
		OBJLoader* GetOBJLoaderBiomeColdWall2() noexcept { return loaderBiomeColdWall2.get(); }
		OBJLoader* GetOBJLoaderBiomeColdWall3() noexcept { return loaderBiomeColdWall3.get(); }
		OBJLoader* GetOBJLoaderBiomeColdWall4() noexcept { return loaderBiomeColdWall4.get(); }
		OBJLoader* GetOBJLoaderBiomeColdWall5() noexcept { return loaderBiomeColdWall5.get(); }

		OBJLoader* GetOBJLoaderBiomeColdPenguin() noexcept { return loaderBiomeColdPenguin.get(); }
		OBJLoader* GetOBJLoaderBiomeColdPenguinWithHat() noexcept { return loaderBiomeColdPenguinWithHat.get(); }
		OBJLoader* GetOBJLoaderBiomeColdPolarBear() noexcept { return loaderBiomeColdPolarBear.get(); }

		OBJLoader* GetOBJLoaderBiomeColdBarrier() noexcept { return loaderBiomeColdBarrier.get(); }
		OBJLoader* GetOBJLoaderBiomeColdSmallCone() noexcept { return loaderBiomeColdSmallCone.get(); }
		OBJLoader* GetOBJLoaderBiomeColdBigCone() noexcept { return loaderBiomeColdBigCone.get(); }

		OBJLoader* GetOBJLoaderBiomeColdSnowman() noexcept { return loaderBiomeColdSnowman.get(); }
		OBJLoader* GetOBJLoaderBiomeColdGift() noexcept { return loaderBiomeColdGift.get(); }
	};
} // namespace RocketRace
