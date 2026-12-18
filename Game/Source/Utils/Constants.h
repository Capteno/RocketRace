#pragma once

#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

namespace RocketRace
{
	// ====================================================================== MOTEUR ====================================================================== //

	constexpr int FRAMES_PER_SECOND = 60;
	constexpr float FRAME_INTERVAL = 1.0f / FRAMES_PER_SECOND;
	constexpr int RESIZE_TIMER = 10;

	constexpr float CLEAR_COLOR[4] = { 0.5f, 0.5f, 0.5f, 0.5f };

	// Outils de développement (caméras libre et de niveau) : Debug seulement
#ifdef _DEBUG
	constexpr bool IS_DEBUG_BUILD = true;
#else
	constexpr bool IS_DEBUG_BUILD = false;
#endif

	// ===================================================================== GAMEPLAY ===================================================================== //

	// ===== Bonus / malus =====
	constexpr int BONUS_MALUS_DURATION = 361;
	constexpr int BOOST_BLUR_DURATION = 60;

	// ===== Redimensionnement =====
	constexpr int RESIZE_DURATION = 181;
	constexpr int RESIZE_INTERVAL = 30;
	constexpr float MIN_WIDTH = 0.1f;
	constexpr float MIN_HEIGHT = 0.25f;
	constexpr float MAX_WIDTH = 0.6f;
	constexpr float MAX_HEIGHT = 0.85f;

	// ====================================================================== CAMERA ====================================================================== //

	// ===== Global =====
	constexpr float FIELD_OF_VIEW = DirectX::XM_PIDIV4;		// angle de vue vertical quand la fenêtre a la hauteur de l'écran
	constexpr float NEAR_PLANE = 0.1f;
	constexpr float FAR_PLANE = 800.0f;
	constexpr float FAR_PLANE_FREE = 2000.0f;
	constexpr float RATIO_WIDTH = 5.0f;
	constexpr float RATIO_HEIGHT = 5.0f;
	constexpr float MOVE_SPEED_FREE = 210.0f;												// unités du monde par seconde
	constexpr float TURN_SPEED_FREE = DirectX::XMConvertToRadians(107.0f);				// rad/s, flèches du clavier
	constexpr float MOUSE_SENSITIVITY_FREE = DirectX::XMConvertToRadians(0.1f);		// rad par unité de déplacement DirectInput (lX, lY : déjà par image)

	constexpr float ENTRY_ABRUPT = 2.3f;
	constexpr float EXIT_ABRUPT = 0.1f;

	// ===== Caméra libre =====
	constexpr bool FREE_CAMERA_ENABLED = IS_DEBUG_BUILD; // accessible avec la touche F
	constexpr float INIT_POS_X_FREE = 0.0f;
	constexpr float INIT_POS_Y_FREE = 750.0f;
	constexpr float INIT_POS_Z_FREE = 0.0f;
	constexpr float INIT_POS_W_FREE = 1.0f;

	constexpr float INIT_DIR_X_FREE = 0.0f;
	constexpr float INIT_DIR_Y_FREE = -0.9f;
	constexpr float INIT_DIR_Z_FREE = 0.1f;
	constexpr float INIT_DIR_W_FREE = 0.0f;

	constexpr float INIT_UP_X_FREE = 0.0f;
	constexpr float INIT_UP_Y_FREE = 1.0f;
	constexpr float INIT_UP_Z_FREE = 0.0f;
	constexpr float INIT_UP_W_FREE = 1.0f;

	constexpr float DIR_Y_MAX_FREE = 1.0f;
	constexpr float DIR_Y_MIN_FREE = -1.0f;

	// ===== Caméra de niveau =====
	constexpr bool LEVEL_CAMERA_ENABLED = IS_DEBUG_BUILD; // accessible avec la touche L
	constexpr float Y_DIFF_LEVEL = 300.0f;
	constexpr float Z_DIFF_LEVEL = 0.0f;
	constexpr float ORIENTATION_LEVEL = 0.0f * DirectX::XM_PI / 2.0f;

	// ===== Première personne =====
	constexpr float Y_DIFF_FIRST = 1.1f;
	constexpr float Z_DIFF_FIRST = 2.3f;
	constexpr float ORIENTATION_FIRST = 0.0f * DirectX::XM_PI / 2.0f;

	// ===== Troisième personne =====
	constexpr float X_DIFF_THIRD = 0.0f;
	constexpr float Y_DIFF_THIRD = 10.0f;
	constexpr float Z_DIFF_THIRD = -35.0f;
	constexpr float ORIENTATION_THIRD = -0.15f * DirectX::XM_PI / 2.0f;

	// ===== Vue arrière =====
	constexpr float Y_DIFF_BACK = 10.0f;
	constexpr float Z_DIFF_BACK = 35.0f;
	constexpr float ORIENTATION_BACK = -0.15f * DirectX::XM_PI / 2.0f;
	constexpr float HEIGHT_FOCUS = 4.0f;

	// ====================================================================== PHYSX ======================================================================= //

	// ===== Global =====
	const physx::PxVec3 UP_PHYSX(0.0f, 1.0f, 0.0f);
	constexpr float TIME_STEP_FACTOR = 2.0f;

	// ===== Planète =====
	constexpr int MASS_GRAVITY_CENTER = 50000;
	constexpr float RADIUS_PLANET = 600.0f;
	constexpr float GRAVITY_VALUE = 110.0f;
	constexpr float PLANET_GRAVITY = MASS_GRAVITY_CENTER * GRAVITY_VALUE / (RADIUS_PLANET * RADIUS_PLANET);	// m/s², la même à toute altitude
	constexpr float SIZE_GRAVITY_CENTER = 10.0f;
	const physx::PxTransform INIT_TRANSFORM_PLANET(physx::PxVec3(0.0f, 0.0f, 0.0f));
	const physx::PxTransform INIT_TRANSFORM_ICE(
		physx::PxVec3(0.340436f, -0.613116f, +0.688868f) * RADIUS_PLANET);
	constexpr float RADIUS_ICE = 200.0f;

	// ===== Obstacles du biome froid =====
	constexpr int END_TURN_ROCK = 2;
	constexpr int END_TURN_AVALANCHE = 4;

	// ===== Boîtes mystères =====
	constexpr float X_BOX_TRIGGER = 2.0f;
	constexpr float Y_BOX_TRIGGER = 4.0f;
	constexpr float Z_BOX_TRIGGER = 2.0f;

	constexpr int PROBA_BOOST = 60;

	constexpr int NB_MYSTERIES_BOX = 25;

	const float ANGLE_ROTATION = physx::PxPi / 100.0f;
	constexpr float AMPLITUDE_OSCI = 0.01f;
	constexpr float SPEED_OSCI = 2.5f;

	// ===== Tempête =====
	constexpr float SIZE_X_STORM = (RADIUS_PLANET + 400.0f) + 100.0f;
	constexpr float SIZE_Y_STORM = 0.1f;
	constexpr float SIZE_Z_STORM = (RADIUS_PLANET + 400.0f) / 2.0f + 100.0f;

	constexpr float INIT_X_POS_STORM = 0.0f;
	constexpr float INIT_Y_POS_STORM = -SIZE_Z_STORM;
	constexpr float INIT_Z_POS_STORM = 0.0f;
	const physx::PxQuat INIT_ROT_STORM = physx::PxQuat(physx::PxPi / 2.0f, physx::PxVec3(1.0f, 0.0f, 0.0f));
	const physx::PxTransform INIT_TRANSFORM_STORM(
		physx::PxVec3(INIT_X_POS_STORM, INIT_Y_POS_STORM, INIT_Z_POS_STORM),
		INIT_ROT_STORM);
	constexpr float MIN_SPEED_STORM = DirectX::XMConvertToRadians(0.05f);	// rad par image, au niveau 1
	constexpr float MAX_SPEED_STORM = DirectX::XMConvertToRadians(0.125f);	// rad par image, limite quand le niveau augmente
	constexpr float LAMBDA = 0.25f;

	// ===== Véhicule =====
	const physx::PxQuat INIT_ROT_VEHICLE =
		physx::PxQuat(physx::PxPi, physx::PxVec3(0.0f, 1.0f, 0.0f)) *
		physx::PxQuat(-2.4f * physx::PxPi / 6.0f, physx::PxVec3(1.0f, 0.0f, 0.0f));
	const physx::PxTransform INIT_TRANSFORM_VEHICLE(
		physx::PxVec3(0.0f, 210.0f, 563.0f),
		INIT_ROT_VEHICLE);
	constexpr float DEFAULT_FRICTION = 1.0f; // adhérence des pneus hors glace
	constexpr float ICE_FRICTION = 0.4f; // adhérence sur le lac gelé (zone IceIn)

	// ===== Vache =====
	constexpr float FORCE_COW = 80000.0f;
	constexpr float DENSITY_COW = 10.0f;
	constexpr float DIFF_RADIUS_COW = -2.0f;

	// ===== Pingouin =====
	constexpr float FORCE_PENGUIN = 80000.0f;
	constexpr float DENSITY_PENGUIN = 80.0f;
	constexpr float DIFF_RADIUS_PENGUIN = -2.0f;

	// ===== Ours polaire =====
	constexpr float FORCE_POLARBEAR = 80000.0f;
	constexpr float DENSITY_POLARBEAR = 200.0f;
	constexpr float DIFF_RADIUS_POLARBEAR = -20.0f;

	// ===== Tunnel =====
	const physx::PxTransform INIT_TRANSFORM_TUNNEL(physx::PxVec3(0.0f, 0.0f, RADIUS_PLANET));
	constexpr float X_TUNNEL = 38.0f;
	constexpr float Y_TUNNEL = 280.0f;
	constexpr float Z_TUNNEL = 130.0f;

	// ===== Déclencheurs =====
	constexpr float X_TRIGGER = 30.0f;
	constexpr float Y_TRIGGER = 30.0f;
	constexpr float Z_TRIGGER = 0.1f;

	constexpr float X_POS_TRIGGER_AB = 0.0f;
	constexpr float Y_POS_TRIGGER_AB = 75.0f;
	constexpr float Z_POS_TRIGGER_AB = -RADIUS_PLANET;

	constexpr float X_POS_TRIGGER_BA = 0.0f;
	constexpr float Y_POS_TRIGGER_BA = 0.0f;
	constexpr float Z_POS_TRIGGER_BA = RADIUS_PLANET;

	const physx::PxQuat ROT_TRIGGER = physx::PxQuat(physx::PxHalfPi, physx::PxVec3(1.0f, 0.0f, 0.0f));

	const physx::PxTransform TRANSFORM_TRIGGER_AB(
		physx::PxVec3(X_POS_TRIGGER_AB, Y_POS_TRIGGER_AB, Z_POS_TRIGGER_AB),
		ROT_TRIGGER);

	const physx::PxTransform TRANSFORM_TRIGGER_BA(
		physx::PxVec3(X_POS_TRIGGER_BA, Y_POS_TRIGGER_BA, Z_POS_TRIGGER_BA),
		ROT_TRIGGER);

	constexpr float X_POS_TRIGGER_GOAL_COW = -5.0f;
	constexpr float Y_POS_TRIGGER_GOAL_COW = 200.0f;
	constexpr float Z_POS_TRIGGER_GOAL_COW = -600.0f;

	const physx::PxTransform TRANSFORM_TRIGGER_GOAL_COW(
		physx::PxVec3(X_POS_TRIGGER_GOAL_COW, Y_POS_TRIGGER_GOAL_COW, Z_POS_TRIGGER_GOAL_COW),
		ROT_TRIGGER);

	constexpr float X_POS_TRIGGER_TUNNEL_WARM_AB = 0.0f;
	constexpr float Y_POS_TRIGGER_TUNNEL_WARM_AB = 145.0f;
	constexpr float Z_POS_TRIGGER_TUNNEL_WARM_AB = -580.0f;

	const physx::PxTransform TRANSFORM_TRIGGER_TUNNEL_WARM_AB(
		physx::PxVec3(X_POS_TRIGGER_TUNNEL_WARM_AB, Y_POS_TRIGGER_TUNNEL_WARM_AB, Z_POS_TRIGGER_TUNNEL_WARM_AB),
		ROT_TRIGGER);

	constexpr float X_POS_TRIGGER_TUNNEL_WARM_BA = 0.0f;
	constexpr float Y_POS_TRIGGER_TUNNEL_WARM_BA = 51.0f;
	constexpr float Z_POS_TRIGGER_TUNNEL_WARM_BA = 598.0f;

	const physx::PxTransform TRANSFORM_TRIGGER_TUNNEL_WARM_BA(
		physx::PxVec3(X_POS_TRIGGER_TUNNEL_WARM_BA, Y_POS_TRIGGER_TUNNEL_WARM_BA, Z_POS_TRIGGER_TUNNEL_WARM_BA),
		ROT_TRIGGER);

	constexpr float X_POS_TRIGGER_TUNNEL_COLD_BA = 0.0f;
	constexpr float Y_POS_TRIGGER_TUNNEL_COLD_BA = -73.0f;
	constexpr float Z_POS_TRIGGER_TUNNEL_COLD_BA = 596.0f;

	const physx::PxTransform TRANSFORM_TRIGGER_TUNNEL_COLD_BA(
		physx::PxVec3(X_POS_TRIGGER_TUNNEL_COLD_BA, Y_POS_TRIGGER_TUNNEL_COLD_BA, Z_POS_TRIGGER_TUNNEL_COLD_BA),
		ROT_TRIGGER);

	constexpr float X_POS_TRIGGER_TUNNEL_COLD_AB = 0.0f;
	constexpr float Y_POS_TRIGGER_TUNNEL_COLD_AB = -98.0f;
	constexpr float Z_POS_TRIGGER_TUNNEL_COLD_AB = -592.0f;

	const physx::PxTransform TRANSFORM_TRIGGER_TUNNEL_COLD_AB(
		physx::PxVec3(X_POS_TRIGGER_TUNNEL_COLD_AB, Y_POS_TRIGGER_TUNNEL_COLD_AB, Z_POS_TRIGGER_TUNNEL_COLD_AB),
		ROT_TRIGGER);

	// ===== Maisons =====
	constexpr float DIFF_RADIUS_HOUSE_1 = -2.0f;
	const physx::PxVec3 HITBOX_SIZE_HOUSE_1 = physx::PxVec3(9.0f, 4.0f, 7.0f);

	constexpr float DIFF_RADIUS_HOUSE_2 = -0.7f;
	const physx::PxVec3 HITBOX_SIZE_HOUSE_2 = physx::PxVec3(5.9f, 4.0f, 6.0f);

	// ===== Particules =====
	constexpr int MAX_PARTICLES = 1000;

	// ==================================================================== DIRECTX11 ===================================================================== //

	constexpr int SHADOW_MAP_SIZE = 2048; // taille des shadow maps (carrées), indépendante de la fenêtre

	// ===== Lumière directionnelle =====
	constexpr DirectX::XMVECTOR INIT_POS_SUNLIGHT{ 0.0f, 1000000.0f, 0.0f, 1.0f };

	constexpr DirectX::XMVECTOR SUN_AMBIENT{ 0.2f, 0.2f, 0.2f, 1.0f };
	constexpr DirectX::XMVECTOR SUN_DIFFUSE{ 1.0f, 1.0f, 1.0f, 1.0f };
	constexpr DirectX::XMVECTOR SUN_SPECULAR{ 0.2f, 0.2f, 0.2f, 1.0f };

	constexpr DirectX::XMVECTOR INIT_POS_MOONLIGHT{ 0.0f, -1000000.0f, 0.0f, 1.0f };

	constexpr DirectX::XMVECTOR MOON_AMBIENT{ 0.2f, 0.2f, 0.2f, 1.0f };
	constexpr DirectX::XMVECTOR MOON_DIFFUSE{ 0.4f, 0.4f, 1.0f, 1.0f };
	constexpr DirectX::XMVECTOR MOON_SPECULAR{ 0.2f, 0.2f, 0.2f, 1.0f };

	constexpr float DIREC_FRUSTUM_HEIGHT = 650.0f;
	constexpr float DIREC_NEAR_PLANE = 0.1f;
	constexpr float DIREC_FAR_PLANE = 650.0f;

	constexpr float DIREC_HALF_SIZE = 100.0f;
	constexpr float DIREC_MAX_ADD_HALF_SIZE = 200.0f;

	// ===== Phares =====
	constexpr DirectX::XMVECTOR HEADLIGHT_AMBIENT{ 1.0f, 1.0f, 0.0f, 1.0f };
	constexpr DirectX::XMVECTOR HEADLIGHT_DIFFUSE{ 1.0f, 1.0f, 0.0f, 1.0f };
	constexpr DirectX::XMVECTOR HEADLIGHT_SPECULAR{ 0.0f, 0.0f, 0.0f, 1.0f };

	constexpr float HEADLIGHT_NEAR_PLANE = 1.8f;
	constexpr float HEADLIGHT_FAR_PLANE = 200.0f;
	constexpr float HEADLIGHT_ATTENUATION_RANGE = 275.0f; // distance où la lumière s'éteint (réglée à l'œil)
	constexpr float HEADLIGHT_FOV = DirectX::XM_PI / 6.0f;
	constexpr float HEADLIGHT_ANGLE_DEV = 0.08f;

	// ===== Spot =====
	constexpr float SPOT_NEAR_PLANE = 1.0f;
	constexpr float SPOT_FAR_PLANE = 20.0f;
	constexpr float SPOT_ATTENUATION_RANGE = 50.0f; // distance où la lumière s'éteint (réglée à l'œil)
	constexpr float SPOT_FOV = DirectX::XM_PI / 2.5f;

	// ===== Projecteur =====
	constexpr float PROJ_NEAR_PLANE = 1.0f;
	constexpr float PROJ_FAR_PLANE = 30.0f;
	constexpr float PROJ_FOV = DirectX::XM_PI / 4.0f;
} // namespace RocketRace
