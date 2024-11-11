#pragma once

#include "PxPhysicsAPI.h"
using namespace physx;


// ====================================================================== MOTEUR ====================================================================== //
																																						
constexpr int	 IMAGES_PAR_SECONDE = 60;																												
constexpr double ECART_TEMPS		= 1.0 / static_cast<double>(IMAGES_PAR_SECONDE);																																												
																																						
// ====================================================================== CAMERA ====================================================================== //

// ================================ GLOBAL ================================ //
																			//
constexpr float PLAN_RAPPROCHE	= 0.1;										//
constexpr float PLAN_ELOIGNE	= 2000.0; // A changer						//
constexpr float RATIO_WIDTH		= 5.0f;										//
constexpr float RATIO_HEIGHT	= 5.0f;										//
constexpr float SPEED			= 0.25f;									//
																			//
constexpr float SENSIBILITY_X	= 0.0001f;									//	
constexpr float SENSIBILITY_Y	= 0.0001f;									//
																			//
constexpr float X_PHYSX_CAMERA	= 1.0f;										//
constexpr float Y_PHYSX_CAMERA	= 1.0f;										//
constexpr float Z_PHYSX_CAMERA	= 2.0f;										//
																			//
// =============================== FREE CAM =============================== //
																			//
constexpr float INIT_POS_X_FREE = 0.0f;										//
constexpr float INIT_POS_Y_FREE = 120.0f;									//
constexpr float INIT_POS_Z_FREE = -100.0f;									//
constexpr float INIT_POS_W_FREE = 1.0f;										//
																			//
constexpr float INIT_DIR_X_FREE = 0.0f;										//
constexpr float INIT_DIR_Y_FREE = 0.0f;										//
constexpr float INIT_DIR_Z_FREE = 1.0f;										//
constexpr float INIT_DIR_W_FREE = 0.0f;										//
																			//
constexpr float INIT_UP_X_FREE	= 0.0f;										//
constexpr float INIT_UP_Y_FREE	= 1.0f;										//
constexpr float INIT_UP_Z_FREE	= 0.0f;										//
constexpr float INIT_UP_W_FREE	= 1.0f;										//
																			//
constexpr float DIR_Y_MAX_FREE	= 1.0f;										//
constexpr float DIR_Y_MIN_FREE	= -1.0f;									//
																			//
// ============================== LEVEL CAM =============================== //
																			//
constexpr float INIT_POS_X_LEVEL	= 0.0f;									//
constexpr float INIT_POS_Y_LEVEL	= 500.0f;								//
constexpr float INIT_POS_Z_LEVEL	= 0.0f;									//
constexpr float INIT_POS_W_LEVEL	= 1.0f;									//
																			//
constexpr float INIT_DIR_X_LEVEL	= 0.0f;									//
constexpr float INIT_DIR_Y_LEVEL	= -1.0f;								//
constexpr float INIT_DIR_Z_LEVEL	= 0.0f;									//
constexpr float INIT_DIR_W_LEVEL	= 0.0f;									//
																			//
constexpr float INIT_UP_X_LEVEL		= 0.0f;									//
constexpr float INIT_UP_Y_LEVEL		= 0.0f;									//
constexpr float INIT_UP_Z_LEVEL		= 1.0f;									//
constexpr float INIT_UP_W_LEVEL		= 0.0f;									//
																			//
// =========================== FIRST PERSON CAM =========================== //
																			//
constexpr float Y_DIFF_FIRST		= 0.0f;									//
constexpr float Z_DIFF_FIRST		= 15.0f;								//
constexpr float ORIENTATION_FIRST	= 0.0f;									//
																			//
// =========================== THIRD PERSON CAM =========================== //
																			//
constexpr float Y_DIFF_THIRD		= 15.0f;								//
constexpr float Z_DIFF_THIRD		= -75.0f;								//
constexpr float ORIENTATION_THIRD	= -0.25f;								//
																			//
// ============================ BACK PERSON CAM =========================== //
																			//
constexpr float Y_DIFF_BACK			= 5.0f;									//
constexpr float Z_DIFF_BACK			= 55.0f;								//
constexpr float ORIENTATION_BACK	= 0.0f;									//
																			//
// ======================================================================== //

// ====================================================================== PHYSX ====================================================================== //

// ================================ PLANET ================================ //
																			//
constexpr int			MASS_GRAVITY_CENTER = 50000;						//
constexpr float			RADIUS_PLANET		= 500.0f;						//
constexpr float			GRAVITY_VALUE		= 60.0f;						//
constexpr float			SIZE_GRAVITY_CENTER	= 10.0f;						//
constexpr float			INIT_X_POS_PLANET	= 0.0f;							//
constexpr float			INIT_Y_POS_PLANET	= 0.0f;							//
constexpr float			INIT_Z_POS_PLANET	= 0.0f;							//
const	  PxTransform	INIT_TRANSFORM_PLANET(								//
						PxVec3(	INIT_X_POS_PLANET,							//
								INIT_Y_POS_PLANET,							//
								INIT_Z_POS_PLANET));						//
																			//
// =============================== VEHICULE =============================== //
																			//
constexpr float			SIZE_X_VEHICLE = 10.0f;								//
constexpr float			SIZE_Y_VEHICLE = 10.0f;								//
constexpr float			SIZE_Z_VEHICLE = 10.0f;								//
const	  PxTransform	INIT_TRANSFORM_VEHICLE(								//
						PxVec3(	INIT_X_POS_PLANET,							//
								INIT_Y_POS_PLANET + RADIUS_PLANET + 1.0f,	// 
								INIT_Z_POS_PLANET), PxQuat(PxIdentity));	//
																			//
// ========================================================================	// 

// ==================================================================== DIRECTX11 ===================================================================== //

// =============================== LUMIERE ================================ //
																			//
constexpr float INIT_X_POS_SUNLIGHT		= -1000.0f;							//
constexpr float INIT_Y_POS_SUNLIGHT		= 1000.0f;							//
constexpr float INIT_Z_POS_SUNLIGHT		= -1500.0f;							//
constexpr float INIT_W_POS_SUNLIGHT		= 1.0f;								//
																			//
constexpr float INIT_X_POS_CAM			= 0.0f;								//
constexpr float INIT_Y_POS_CAM			= 3.0f;								//
constexpr float INIT_Z_POS_CAM			= -5.0f;							//
constexpr float INIT_W_POS_CAM			= 1.0f;								//
																			//
constexpr float INIT_X_VALUE_AMBIENT	= 0.2f;								//
constexpr float INIT_Y_VALUE_AMBIENT	= 0.2f;								//
constexpr float INIT_Z_VALUE_AMBIENT	= 0.2f;								//
constexpr float INIT_W_VALUE_AMBIENT	= 1.0f;								//
																			//
constexpr float INIT_X_VALUE_DIFFUSE	= 1.0f;								//
constexpr float INIT_Y_VALUE_DIFFUSE	= 1.0f;								//
constexpr float INIT_Z_VALUE_DIFFUSE	= 1.0f;								//
constexpr float INIT_W_VALUE_DIFFUSE	= 1.0f;								//
																			//
constexpr float INIT_X_VALUE_SPECULAR	= 0.6f;								//
constexpr float INIT_Y_VALUE_SPECULAR	= 0.6f;								//
constexpr float INIT_Z_VALUE_SPECULAR	= 0.6f;								//
constexpr float INIT_W_VALUE_SPECULAR	= 1.0f;								//
																			//
// ========================================================================	// 