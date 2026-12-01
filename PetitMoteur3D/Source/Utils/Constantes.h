#pragma once

#include "PxPhysicsAPI.h"
#include <DirectXMath.h>
#include <climits>


using namespace physx;
using namespace DirectX;


// ====================================================================== MOTEUR ====================================================================== //
																																						
constexpr int		IMAGES_PAR_SECONDE	= 60;																												
constexpr float		ECART_TEMPS			= 1.0f / IMAGES_PAR_SECONDE;	

constexpr float  COULEUR[4]			= { 0.5f, 0.5f, 0.5f, 0.5f };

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
constexpr float PLAN_RAPPROCHE		= 0.1f;									//
constexpr float PLAN_ELOIGNE		= 800.0f;								//
constexpr float PLAN_ELOIGNE_FREE	= 2000.0f;								//
constexpr float RATIO_WIDTH			= 5.0f;									//
constexpr float RATIO_HEIGHT		= 5.0f;									//
constexpr float SPEED				= 140.25f;								//
																			//
constexpr float SENSIBILITY_X		= 0.0001f;								//	
constexpr float SENSIBILITY_Y		= 0.0001f;								//
																			//
constexpr float ENTRY_BRUSQUE		= 2.3f;									//
constexpr float EXIT_BRUSQUE		= 0.1f;									//			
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
constexpr float ORIENTATION_LEVEL	= 0.0f * XM_PI / 2.0f;					//
																			//
// =========================== FIRST PERSON CAM =========================== //
																			//
constexpr float Y_DIFF_FIRST		= 1.1f;									//
constexpr float Z_DIFF_FIRST		= 2.3f;									//
constexpr float ORIENTATION_FIRST	= 0.0f * XM_PI / 2.0f;					//
																			//
// =========================== THIRD PERSON CAM =========================== //
constexpr float X_DIFF_THIRD		= 0.0f;									//
constexpr float Y_DIFF_THIRD		= 10.0f;								//
constexpr float Z_DIFF_THIRD		= -35.0f;								//
constexpr float ORIENTATION_THIRD	= -0.15f * XM_PI / 2.0f;				//
																			//
// ============================ BACK PERSON CAM =========================== //
																			//
constexpr float Y_DIFF_BACK			= 10.0f;								//
constexpr float Z_DIFF_BACK			= 35.0f;								//
constexpr float ORIENTATION_BACK	= -0.15f * XM_PI / 2.0f;				//
constexpr float HEIGHT_FOCUS		= 4.0f;									//
																			//
// ======================================================================== //

// ====================================================================== PHYSX ====================================================================== //

// ======================================================================== //
																			//
const	  PxVec3		UP_PHYSX			(0.f, 1.0f, 0.0f);				//
constexpr float			TIME_STEP_FACTOR = 2.0f;							//
																			//
// ================================ PLANET ================================ //
																			//
constexpr int			MASS_GRAVITY_CENTER = 50000;						//
constexpr float			RADIUS_PLANET		= 600.0f;						//
constexpr float			GRAVITY_VALUE		= 110.0f;						//
constexpr float			SIZE_GRAVITY_CENTER	= 10.0f;						//
const	  PxTransform	INIT_TRANSFORM_PLANET(PxVec3(0.0f, 0.0f, 0.0f));	//
const	  PxTransform	INIT_TRANSFORM_GLACE(								//
						PxVec3(	0.340436f,									//
								-0.613116f,									//
								+0.688868f) * RADIUS_PLANET);				//
constexpr float			RADIUS_GLACE = 200.0f;//0.167587f* RADIUS_PLANET;   //
																			//
// ========================= BIOME FROID OBSTACLES ======================== //
																			//
constexpr int			END_TURN_ROCHE = 2;									//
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
const float				ANGLE_ROTATION		= PxPi / 100.0f;				//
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
const     PxQuat		INIT_ROT_STORM	 =									//
						PxQuat(PxPi / 2.0f, PxVec3(1.0f, 0.0f, 0.0f));		//
const	  PxTransform	INIT_TRANSFORM_STORM(								//
						PxVec3(	INIT_X_POS_STORM,							//
								INIT_Y_POS_STORM,							//
								INIT_Z_POS_STORM),							//
								INIT_ROT_STORM);							//
const float			MIN_SPEED_STORM = PxPi / 1800.0f * (4.0f) / 8.0f;		//
const float			MAX_SPEED_STORM = PxPi / 1800.0f * (10.0f) / 8.0f;		//
constexpr float		LAMBDA = 0.25f;											//
																			//
// =============================== VEHICULE =============================== //
																			//
const     PxQuat		INIT_ROT_VEHICLE =									//
						PxQuat(PxPi, PxVec3(0.0f, 1.0f, 0.0f)) *			//
						PxQuat(-2.4f*PxPi/6.0f, PxVec3(1.0f, 0.0f, 0.0f));	//
const	  PxTransform	INIT_TRANSFORM_VEHICLE(								//
						PxVec3(	0.0f,										//
								210.0f,										// 
								563.0f),									//
								INIT_ROT_VEHICLE);							//
																			//
// ================================= VACHE ================================	//  
																			//
constexpr float			FORCE_VACHE			= 80000.0f;						//
constexpr float			DENSITY_VACHE		= 10.0f;						//
constexpr float			DIFF_RADIUS_VACHE	= -2.0f;						//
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
const	  PxTransform	INIT_TRANSFORM_TUNNEL(								//
						PxVec3(	0.0f, 0.0f, RADIUS_PLANET));				//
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
const     PxQuat		ROT_TRIGGER			=								//
						PxQuat(45.0f*PxPi/2.0f, PxVec3(1.0f, 0.0f, 0.0f));	//
																			//
const	  PxTransform	TRANSFORM_TRIGGER_AB(								//
						PxVec3(	X_POS_TRIGGER_AB,							//
								Y_POS_TRIGGER_AB,							// 
								Z_POS_TRIGGER_AB),							//
								ROT_TRIGGER);								//
																			//
const	  PxTransform	TRANSFORM_TRIGGER_BA(								//
						PxVec3(	X_POS_TRIGGER_BA,							//
								Y_POS_TRIGGER_BA,							// 
								Z_POS_TRIGGER_BA),							//
								ROT_TRIGGER);								//
																			//
constexpr float			X_POS_TRIGGER_GOAL_VACHE = -5.0f;					//
constexpr float			Y_POS_TRIGGER_GOAL_VACHE = 200.0f;					//
constexpr float			Z_POS_TRIGGER_GOAL_VACHE = -600.0f;					//
																			//
const	  PxTransform	TRANSFORM_TRIGGER_GOAL_VACHE(						//
						PxVec3(	X_POS_TRIGGER_GOAL_VACHE,					//
								Y_POS_TRIGGER_GOAL_VACHE,					// 
								Z_POS_TRIGGER_GOAL_VACHE),					//
								ROT_TRIGGER);								//
																			//
constexpr float			X_POS_TRIGGER_TUNNEL_CHAUD_AB = 0.0f;				//
constexpr float			Y_POS_TRIGGER_TUNNEL_CHAUD_AB = 145.0f;				//
constexpr float			Z_POS_TRIGGER_TUNNEL_CHAUD_AB = -580.0f;			//
																			//
const	  PxTransform	TRANSFORM_TRIGGER_TUNNEL_CHAUD_AB(					//
						PxVec3(	X_POS_TRIGGER_TUNNEL_CHAUD_AB,				//
								Y_POS_TRIGGER_TUNNEL_CHAUD_AB,				// 
								Z_POS_TRIGGER_TUNNEL_CHAUD_AB),				//
								ROT_TRIGGER);								//
																			//
constexpr float			X_POS_TRIGGER_TUNNEL_CHAUD_BA = 0.0f;				//
constexpr float			Y_POS_TRIGGER_TUNNEL_CHAUD_BA = 51.0f;				//
constexpr float			Z_POS_TRIGGER_TUNNEL_CHAUD_BA = 598.0f;				//
																			//
																			// 	
const	  PxTransform	TRANSFORM_TRIGGER_TUNNEL_CHAUD_BA(					//
						PxVec3(	X_POS_TRIGGER_TUNNEL_CHAUD_BA,				//
								Y_POS_TRIGGER_TUNNEL_CHAUD_BA,				// 
								Z_POS_TRIGGER_TUNNEL_CHAUD_BA),				//
								ROT_TRIGGER);								//
																			//
constexpr float			X_POS_TRIGGER_TUNNEL_FROID_BA = 0.0f;				//
constexpr float			Y_POS_TRIGGER_TUNNEL_FROID_BA = -73.0f;				//
constexpr float			Z_POS_TRIGGER_TUNNEL_FROID_BA = 596.0f;				//
																			//
const	  PxTransform	TRANSFORM_TRIGGER_TUNNEL_FROID_BA(					//
						PxVec3(	X_POS_TRIGGER_TUNNEL_FROID_BA,				//
								Y_POS_TRIGGER_TUNNEL_FROID_BA,				// 
								Z_POS_TRIGGER_TUNNEL_FROID_BA),				//
								ROT_TRIGGER);								//
																			//
constexpr float			X_POS_TRIGGER_TUNNEL_FROID_AB = 0.0f;				//
constexpr float			Y_POS_TRIGGER_TUNNEL_FROID_AB = -98.0f;				//
constexpr float			Z_POS_TRIGGER_TUNNEL_FROID_AB = -592.0f;			//
																			//	
const	  PxTransform	TRANSFORM_TRIGGER_TUNNEL_FROID_AB(					//
						PxVec3(	X_POS_TRIGGER_TUNNEL_FROID_AB,				//
								Y_POS_TRIGGER_TUNNEL_FROID_AB,				// 
								Z_POS_TRIGGER_TUNNEL_FROID_AB),				//
								ROT_TRIGGER);								//
																			//
// ================================ MAISON ================================	//
																			//
constexpr float		DIFF_RADIUS_HOUSE_1			= -2.0f;					//
const	  PxVec3	HITBOX_SIZE_HOUSE_1			= PxVec3(9.0f, 4.0f, 7.0f);	//
																			//
constexpr float		DIFF_RADIUS_HOUSE_2			= -0.7f;					//
const	  PxVec3	HITBOX_SIZE_HOUSE_2			= PxVec3(5.9f, 4.0f, 6.0f);	//
																			//
																			//
// ============================== PARTICULES ==============================	//
																			//
constexpr int		MAX_PARTICLES = 1000;									//
																			//
																			//
// ==================================================================== DIRECTX11 ===================================================================== //
																			//
// =============================== LUMIERE ================================ //
																			//	
constexpr int		NB_LIGHTS = 9;											//
																			//	
// ---------------------------- Directionnelle ---------------------------- //
																			// 	
constexpr XMVECTOR	INIT_POS_SUNLIGHT	{ 0.0f, 1000000.0f, 0.0f, 1.0f };	//
																			//
constexpr XMVECTOR	SUN_AMBIENT		{ 0.2f, 0.2f, 0.2f, 1.0f };				//
constexpr XMVECTOR	SUN_DIFFUSE		{ 1.0f, 1.0f, 1.0f, 1.0f };				//
constexpr XMVECTOR	SUN_SPECULAR	{ 0.2f, 0.2f, 0.2f, 1.0f };				//
																			//
constexpr XMVECTOR	INIT_POS_MOONLIGHT	{ 0.0f, -1000000.0f, 0.0f, 1.0f };	//
																			//		
constexpr XMVECTOR	MOON_AMBIENT	{ 0.2f, 0.2f, 0.2f, 1.0f };				//
constexpr XMVECTOR	MOON_DIFFUSE	{ 0.4f, 0.4f, 1.0f, 1.0f };				//
constexpr XMVECTOR	MOON_SPECULAR	{ 0.2f, 0.2f, 0.2f, 1.0f };				//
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
constexpr XMVECTOR	HEADLIGHT_AMBIENT{ 1.0f, 1.0f, 0.0f, 1.0f };			//
constexpr XMVECTOR	HEADLIGHT_DIFFUSE{ 1.0f, 1.0f, 0.0f, 1.0f };			//
constexpr XMVECTOR	HEADLIGHT_SPECULAR{ 0.0f, 0.0f, 0.0f, 1.0f };			//
																			//
constexpr float		HEADLIGHT_NEAR_PLANE = 1.8f;							//
constexpr float		HEADLIGHT_FAR_PLANE = 200.0f;							//
constexpr float		HEADLIGHT_FOV = XM_PI / 6.0f;							//
constexpr float		HEADLIGHT_ANGLE_DEV = 0.08f;							//
																			//
// --------------------------------- Spot --------------------------------- //
																			//
constexpr float		SPOT_NEAR_PLANE = 1.0f;									//
constexpr float		SPOT_FAR_PLANE = 20.0f;									//
constexpr float		SPOT_FOV = XM_PI / 2.5f;								//
																			//
// --------------------------------- Proj --------------------------------- //
																			//
constexpr float		PROJ_NEAR_PLANE = 1.0f;									//
constexpr float		PROJ_FAR_PLANE = 30.0f;									//
constexpr float		PROJ_FOV = XM_PI / 4.0f;								//
																			// 
// ========================================================================	// 
