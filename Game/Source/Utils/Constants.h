#pragma once

#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

namespace RocketRace
{
	// ====================================================================== MOTEUR ====================================================================== //

	constexpr int		FRAMES_PER_SECOND		= 60;																												
	constexpr float		FRAME_INTERVAL			= 1.0f / FRAMES_PER_SECOND;	
	constexpr int		RESIZE_TIMER			= 10;	

	constexpr float  CLEAR_COLOR[4]			= { 0.5f, 0.5f, 0.5f, 0.5f };

	// ====================================================================== MOTEUR ====================================================================== //

	constexpr int BONUS_MALUS_DURATION = 361;
	constexpr int BOOST_BLUR_DURATION = 60;

	constexpr int RESIZE_DURATION	= 181;
	constexpr int RESIZE_INTERVAL	= 30;
	constexpr float MIN_WIDTH		= 0.1f;
	constexpr float MIN_HEIGHT		= 0.25f;
	constexpr float MAX_WIDTH		= 0.6f;
	constexpr float MAX_HEIGHT		= 0.85f;

	// ====================================================================== CAMERA ====================================================================== //

	// ================================ GLOBAL ================================ //
																				//
	constexpr float NEAR_PLANE		= 0.1f;									//
	constexpr float FAR_PLANE		= 800.0f;								//
	constexpr float FAR_PLANE_FREE	= 2000.0f;								//
	constexpr float RATIO_WIDTH			= 5.0f;									//
	constexpr float RATIO_HEIGHT		= 5.0f;									//
	constexpr float SPEED				= 140.25f;								//
																				//
	constexpr float SENSITIVITY_X		= 0.0001f;								//	
	constexpr float SENSITIVITY_Y		= 0.0001f;								//
																				//
	constexpr float ENTRY_ABRUPT		= 2.3f;									//
	constexpr float EXIT_ABRUPT		= 0.1f;									//			
																				// 
	// =============================== FREE CAM =============================== //
																				//
	constexpr float INIT_POS_X_FREE		= 0.0f;									//
	constexpr float INIT_POS_Y_FREE		= 750.0f;								//
	constexpr float INIT_POS_Z_FREE		= 0.0f;									//
	constexpr float INIT_POS_W_FREE		= 1.0f;									//
																				//
	constexpr float INIT_DIR_X_FREE		= 0.0f;									//
	constexpr float INIT_DIR_Y_FREE		= -0.9f;								//
	constexpr float INIT_DIR_Z_FREE		= 0.1f;									//
	constexpr float INIT_DIR_W_FREE		= 0.0f;									//
																				//
	constexpr float INIT_UP_X_FREE		= 0.0f;									//
	constexpr float INIT_UP_Y_FREE		= 1.0f;									//
	constexpr float INIT_UP_Z_FREE		= 0.0f;									//
	constexpr float INIT_UP_W_FREE		= 1.0f;									//
																				//
	constexpr float DIR_Y_MAX_FREE		= 1.0f;									//
	constexpr float DIR_Y_MIN_FREE		= -1.0f;								//
																				//
	// ============================== LEVEL CAM =============================== //
																				//
	constexpr float Y_DIFF_LEVEL		= 300.0f;								//
	constexpr float Z_DIFF_LEVEL		= 0.0f;									//
	constexpr float ORIENTATION_LEVEL	= 0.0f * DirectX::XM_PI / 2.0f;					//
																				//
	// =========================== FIRST PERSON CAM =========================== //
																				//
	constexpr float Y_DIFF_FIRST		= 1.1f;									//
	constexpr float Z_DIFF_FIRST		= 2.3f;									//
	constexpr float ORIENTATION_FIRST	= 0.0f * DirectX::XM_PI / 2.0f;					//
																				//
	// =========================== THIRD PERSON CAM =========================== //
	constexpr float X_DIFF_THIRD		= 0.0f;									//
	constexpr float Y_DIFF_THIRD		= 10.0f;								//
	constexpr float Z_DIFF_THIRD		= -35.0f;								//
	constexpr float ORIENTATION_THIRD	= -0.15f * DirectX::XM_PI / 2.0f;				//
																				//
	// ============================ BACK PERSON CAM =========================== //
																				//
	constexpr float Y_DIFF_BACK			= 10.0f;								//
	constexpr float Z_DIFF_BACK			= 35.0f;								//
	constexpr float ORIENTATION_BACK	= -0.15f * DirectX::XM_PI / 2.0f;				//
	constexpr float HEIGHT_FOCUS		= 4.0f;									//
																				//
	// ======================================================================== //

	// ====================================================================== PHYSX ====================================================================== //

	// ======================================================================== //
																				//
	const	  physx::PxVec3		UP_PHYSX			(0.0f, 1.0f, 0.0f);				//
	constexpr float			TIME_STEP_FACTOR = 2.0f;							//
																				//
	// ================================ PLANET ================================ //
																				//
	constexpr int			MASS_GRAVITY_CENTER = 50000;						//
	constexpr float			RADIUS_PLANET		= 600.0f;						//
	constexpr float			GRAVITY_VALUE		= 110.0f;						//
	constexpr float			SIZE_GRAVITY_CENTER	= 10.0f;						//
	const	  physx::PxTransform	INIT_TRANSFORM_PLANET(physx::PxVec3(0.0f, 0.0f, 0.0f));	//
	const	  physx::PxTransform	INIT_TRANSFORM_ICE(								//
							physx::PxVec3(	0.340436f,									//
									-0.613116f,									//
									+0.688868f) * RADIUS_PLANET);				//
	constexpr float			RADIUS_ICE = 200.0f;//0.167587f* RADIUS_PLANET;   //
																				//
	// ========================= BIOME FROID OBSTACLES ======================== //
																				//
	constexpr int			END_TURN_ROCK = 2;									//
	constexpr int			END_TURN_AVALANCHE = 4;								//
																				//
	// =============================== TRIGGER ================================ //
																				//
	constexpr float			X_BOX_TRIGGER		= 2.0f;							//
	constexpr float			Y_BOX_TRIGGER		= 4.0f;							//
	constexpr float			Z_BOX_TRIGGER		= 2.0f;							//
																				//
	constexpr int			PROBA_BOOST			= 60;							//
																				//
	constexpr int			NB_POS_MYSTERIES_BOX= 43;							//
	constexpr int			NB_MYSTERIES_BOX	= 25;							//
																				//
	const float				ANGLE_ROTATION		= physx::PxPi / 100.0f;				//
	constexpr float			AMPLITUDE_OSCI		= 0.01f;						//
	constexpr float			SPEED_OSCI			= 2.5f;							//
																				// 
	// ================================ STORM ================================= //
																				//
	constexpr float			SIZE_X_STORM = (RADIUS_PLANET+400.0f) + 100.0f;		//
	constexpr float			SIZE_Y_STORM = 0.1f;								//
	constexpr float			SIZE_Z_STORM = (RADIUS_PLANET+400.0f)/2.0f + 100.0f;//
																				//
	constexpr float			INIT_X_POS_STORM = 0.0f;							//
	constexpr float			INIT_Y_POS_STORM = -SIZE_Z_STORM;					//
	constexpr float			INIT_Z_POS_STORM = 0.0f;							//
	const     physx::PxQuat		INIT_ROT_STORM	 =									//
							physx::PxQuat(physx::PxPi / 2.0f, physx::PxVec3(1.0f, 0.0f, 0.0f));		//
	const	  physx::PxTransform	INIT_TRANSFORM_STORM(								//
							physx::PxVec3(	INIT_X_POS_STORM,							//
									INIT_Y_POS_STORM,							//
									INIT_Z_POS_STORM),							//
									INIT_ROT_STORM);							//
	const float			MIN_SPEED_STORM = physx::PxPi / 1800.0f * (4.0f) / 8.0f;		//
	const float			MAX_SPEED_STORM = physx::PxPi / 1800.0f * (10.0f) / 8.0f;		//
	constexpr float		LAMBDA = 0.25f;											//
																				//
	// =============================== VEHICULE =============================== //
																				//
	const     physx::PxQuat		INIT_ROT_VEHICLE =									//
							physx::PxQuat(physx::PxPi, physx::PxVec3(0.0f, 1.0f, 0.0f)) *			//
							physx::PxQuat(2.4f*physx::PxPi/6.0f, physx::PxVec3(1.0f, 0.0f, 0.0f));	//
	const	  physx::PxTransform	INIT_TRANSFORM_VEHICLE(								//
							physx::PxVec3(	0.0f,										//
									210.0f,										// 
									-563.0f),									//
									INIT_ROT_VEHICLE);							//
	constexpr float			DEFAULT_FRICTION = 1.0f;								// adhérence des pneus hors glace
	constexpr float			ICE_FRICTION = 0.4f;									// adhérence sur le lac gelé (zone IceIn)
																				//
	// ================================= VACHE ================================	//  
																				//
	constexpr float			FORCE_COW			= 80000.0f;						//
	constexpr float			DENSITY_COW			= 10.0f;						//
	constexpr float			DIFF_RADIUS_COW		= -2.0f;						//
																				// 
	// ================================= PENGUIN ============================== //  
																				//
	constexpr float			FORCE_PENGUIN = 80000.0f;							//
	constexpr float			DENSITY_PENGUIN = 80.0f;							//
	constexpr float			DIFF_RADIUS_PENGUIN = -2.0f;						//
																				// 
	// ================================ POLAR BEAR ============================ //  
																				//
	constexpr float			FORCE_POLARBEAR = 80000.0f;							//
	constexpr float			DENSITY_POLARBEAR = 200.0f;							//
	constexpr float			DIFF_RADIUS_POLARBEAR = -20.0f;						//
																				// 
	// ================================ TUNNEL ================================	// 
																				//
	const	  physx::PxTransform	INIT_TRANSFORM_TUNNEL(						//
					physx::PxVec3(	0.0f, 0.0f, RADIUS_PLANET));				//
	constexpr float			X_TUNNEL			= 38.0f;						//
	constexpr float			Y_TUNNEL			= 280.0f;						//
	constexpr float			Z_TUNNEL			= 130.0f;						//
																				//
	// ================================ TRIGGER ===============================	//
																				//
	constexpr float			X_TRIGGER			= 30.0f;						//
	constexpr float			Y_TRIGGER			= 30.0f;						//
	constexpr float			Z_TRIGGER			= 0.1f;							//
																				//
	constexpr float			X_POS_TRIGGER_AB	= 0.0f;							//
	constexpr float			Y_POS_TRIGGER_AB	= 75.0f;						//
	constexpr float			Z_POS_TRIGGER_AB	= -RADIUS_PLANET;				//
																				//
	constexpr float			X_POS_TRIGGER_BA	= 0.0f;							//
	constexpr float			Y_POS_TRIGGER_BA	= 0.0f;							//
	constexpr float			Z_POS_TRIGGER_BA	= RADIUS_PLANET;				//
																				//
	const     physx::PxQuat		ROT_TRIGGER			=								//
							physx::PxQuat(45.0f*physx::PxPi/2.0f, physx::PxVec3(1.0f, 0.0f, 0.0f));	//
																				//
	const	  physx::PxTransform	TRANSFORM_TRIGGER_AB(								//
							physx::PxVec3(	X_POS_TRIGGER_AB,							//
									Y_POS_TRIGGER_AB,							// 
									Z_POS_TRIGGER_AB),							//
									ROT_TRIGGER);								//
																				//
	const	  physx::PxTransform	TRANSFORM_TRIGGER_BA(								//
							physx::PxVec3(	X_POS_TRIGGER_BA,							//
									Y_POS_TRIGGER_BA,							// 
									Z_POS_TRIGGER_BA),							//
									ROT_TRIGGER);								//
																				//
	constexpr float			X_POS_TRIGGER_GOAL_COW = -5.0f;					//
	constexpr float			Y_POS_TRIGGER_GOAL_COW = 200.0f;					//
	constexpr float			Z_POS_TRIGGER_GOAL_COW = -600.0f;					//
																				//
	const	  physx::PxTransform	TRANSFORM_TRIGGER_GOAL_COW(						//
							physx::PxVec3(	X_POS_TRIGGER_GOAL_COW,					//
									Y_POS_TRIGGER_GOAL_COW,					// 
									Z_POS_TRIGGER_GOAL_COW),					//
									ROT_TRIGGER);								//
																				//
	constexpr float			X_POS_TRIGGER_TUNNEL_WARM_AB = 0.0f;				//
	constexpr float			Y_POS_TRIGGER_TUNNEL_WARM_AB = 145.0f;				//
	constexpr float			Z_POS_TRIGGER_TUNNEL_WARM_AB = -580.0f;			//
																				//
	const	  physx::PxTransform	TRANSFORM_TRIGGER_TUNNEL_WARM_AB(					//
							physx::PxVec3(	X_POS_TRIGGER_TUNNEL_WARM_AB,				//
									Y_POS_TRIGGER_TUNNEL_WARM_AB,				// 
									Z_POS_TRIGGER_TUNNEL_WARM_AB),				//
									ROT_TRIGGER);								//
																				//
	constexpr float			X_POS_TRIGGER_TUNNEL_WARM_BA = 0.0f;				//
	constexpr float			Y_POS_TRIGGER_TUNNEL_WARM_BA = 51.0f;				//
	constexpr float			Z_POS_TRIGGER_TUNNEL_WARM_BA = 598.0f;				//
																				//
																				// 	
	const	  physx::PxTransform	TRANSFORM_TRIGGER_TUNNEL_WARM_BA(					//
							physx::PxVec3(	X_POS_TRIGGER_TUNNEL_WARM_BA,				//
									Y_POS_TRIGGER_TUNNEL_WARM_BA,				// 
									Z_POS_TRIGGER_TUNNEL_WARM_BA),				//
									ROT_TRIGGER);								//
																				//
	constexpr float			X_POS_TRIGGER_TUNNEL_COLD_BA = 0.0f;				//
	constexpr float			Y_POS_TRIGGER_TUNNEL_COLD_BA = -73.0f;				//
	constexpr float			Z_POS_TRIGGER_TUNNEL_COLD_BA = 596.0f;				//
																				//
	const	  physx::PxTransform	TRANSFORM_TRIGGER_TUNNEL_COLD_BA(					//
							physx::PxVec3(	X_POS_TRIGGER_TUNNEL_COLD_BA,				//
									Y_POS_TRIGGER_TUNNEL_COLD_BA,				// 
									Z_POS_TRIGGER_TUNNEL_COLD_BA),				//
									ROT_TRIGGER);								//
																				//
	constexpr float			X_POS_TRIGGER_TUNNEL_COLD_AB = 0.0f;				//
	constexpr float			Y_POS_TRIGGER_TUNNEL_COLD_AB = -98.0f;				//
	constexpr float			Z_POS_TRIGGER_TUNNEL_COLD_AB = -592.0f;			//
																				//	
	const	  physx::PxTransform	TRANSFORM_TRIGGER_TUNNEL_COLD_AB(					//
							physx::PxVec3(	X_POS_TRIGGER_TUNNEL_COLD_AB,				//
									Y_POS_TRIGGER_TUNNEL_COLD_AB,				// 
									Z_POS_TRIGGER_TUNNEL_COLD_AB),				//
									ROT_TRIGGER);								//
																				//
	// ================================ MAISON ================================	//
																				//
	constexpr float		DIFF_RADIUS_HOUSE_1			= -2.0f;					//
	const	  physx::PxVec3	HITBOX_SIZE_HOUSE_1			= physx::PxVec3(9.0f, 4.0f, 7.0f);	//
																				//
	constexpr float		DIFF_RADIUS_HOUSE_2			= -0.7f;					//
	const	  physx::PxVec3	HITBOX_SIZE_HOUSE_2			= physx::PxVec3(5.9f, 4.0f, 6.0f);	//
																				//
																				//
	// ============================== PARTICULES ==============================	//
																				//
	constexpr int		MAX_PARTICLES = 1000;									//
																				//
																				//
	// ==================================================================== DIRECTX11 ===================================================================== //
																				//
	constexpr int		SHADOW_MAP_SIZE = 2048;									// taille des shadow maps (carrées), indépendante de la fenêtre
																				//
	// ---------------------------- Directionnelle ---------------------------- //
																				// 	
	constexpr DirectX::XMVECTOR	INIT_POS_SUNLIGHT	{ 0.0f, 1000000.0f, 0.0f, 1.0f };	//
																				//
	constexpr DirectX::XMVECTOR	SUN_AMBIENT		{ 0.2f, 0.2f, 0.2f, 1.0f };				//
	constexpr DirectX::XMVECTOR	SUN_DIFFUSE		{ 1.0f, 1.0f, 1.0f, 1.0f };				//
	constexpr DirectX::XMVECTOR	SUN_SPECULAR	{ 0.2f, 0.2f, 0.2f, 1.0f };				//
																				//
	constexpr DirectX::XMVECTOR	INIT_POS_MOONLIGHT	{ 0.0f, -1000000.0f, 0.0f, 1.0f };	//
																				//		
	constexpr DirectX::XMVECTOR	MOON_AMBIENT	{ 0.2f, 0.2f, 0.2f, 1.0f };				//
	constexpr DirectX::XMVECTOR	MOON_DIFFUSE	{ 0.4f, 0.4f, 1.0f, 1.0f };				//
	constexpr DirectX::XMVECTOR	MOON_SPECULAR	{ 0.2f, 0.2f, 0.2f, 1.0f };				//
																				//
	constexpr float		DIREC_FRUSTUM_HEIGHT	= 650.0f;						//
	constexpr float		DIREC_NEAR_PLANE		= 0.1f;							//
	constexpr float		DIREC_FAR_PLANE			= 650.0f;						//
																				//
	constexpr float		DIREC_HALF_SIZE			= 100.0f;						//
	constexpr float		DIREC_MAX_ADD_HALF_SIZE = 200.0f;						//
																				// 
	// ------------------------------ Headlight ------------------------------- //
																				// 	
	constexpr DirectX::XMVECTOR	HEADLIGHT_AMBIENT{ 1.0f, 1.0f, 0.0f, 1.0f };			//
	constexpr DirectX::XMVECTOR	HEADLIGHT_DIFFUSE{ 1.0f, 1.0f, 0.0f, 1.0f };			//
	constexpr DirectX::XMVECTOR	HEADLIGHT_SPECULAR{ 0.0f, 0.0f, 0.0f, 1.0f };			//
																				//
	constexpr float		HEADLIGHT_NEAR_PLANE = 1.8f;							//
	constexpr float		HEADLIGHT_FAR_PLANE = 200.0f;							//
	constexpr float		HEADLIGHT_ATTENUATION_RANGE = 275.0f;					// distance où la lumière s'éteint (réglée à l'œil)
	constexpr float		HEADLIGHT_FOV = DirectX::XM_PI / 6.0f;							//
	constexpr float		HEADLIGHT_ANGLE_DEV = 0.08f;							//
																				//
	// --------------------------------- Spot --------------------------------- //
																				//
	constexpr float		SPOT_NEAR_PLANE = 1.0f;									//
	constexpr float		SPOT_FAR_PLANE = 20.0f;									//
	constexpr float		SPOT_ATTENUATION_RANGE = 50.0f;							// distance où la lumière s'éteint (réglée à l'œil)
	constexpr float		SPOT_FOV = DirectX::XM_PI / 2.5f;								//
																				//
	// --------------------------------- Proj --------------------------------- //
																				//
	constexpr float		PROJ_NEAR_PLANE = 1.0f;									//
	constexpr float		PROJ_FAR_PLANE = 30.0f;									//
	constexpr float		PROJ_FOV = DirectX::XM_PI / 4.0f;								//
																				// 
	// ========================================================================	// 
} // namespace RocketRace
