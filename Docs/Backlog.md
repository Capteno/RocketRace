# Backlog

Améliorations reportées après la version « rendu 2024 » (code propre, rendu et gameplay inchangés).
Chaque point indique où regarder et la piste de correction ; rien n'a été mesuré.

## Performance

### PhysX : acteurs statiques retirés puis remis dans la scène à chaque image
- **Où :** `Space/PlanetManager.cpp` (`UpdatePhysXActors`) → `Space/Biome.cpp` (`UpdateStaticActorsFromPhysXScene`) → `PhysX/PhysXManager.cpp` (`IsActorInAreaVehicle`).
- **Problème :** environ 1 000 obstacles par biome sont testés chaque image, et tous les acteurs statiques (sauf sphère, tempête, équateur) sont retirés puis remis. PhysX recrée ses paires de contact et sa structure de requêtes 60 fois par seconde.
- **Piste :** ne changer que ce qui change (`actor->getScene() != nullptr` pour savoir s'il est dans la scène) ; tester le tour avant `IsActorInAreaVehicle` ; lire la position de la voiture et de la caméra une seule fois par image.

### Ombres calculées pour des lumières éteintes
- **Où :** `Render/FrameRenderer.cpp` (boucle des shadow maps).
- **Problème :** hors du tunnel, les 3 spots et les 2 projecteurs ont ambiant, diffus et spéculaire à zéro ; la nuit, le soleil et la lune aussi. Leur shadow map est quand même dessinée, et leur frustum contient la planète (environ 47 000 triangles).
- **Piste :** `LightManager::IsLit(id)` (vrai si une des trois composantes est non nulle) ; ne dessiner que si la lumière éclaire, en gardant l'effacement de la shadow map.

### Boucle principale qui occupe un cœur à 100 %
- **Où :** `Core/WindowsEngine.cpp` (`Run`, `Animation`).
- **Problème :** en attendant la prochaine image (1/60 s), la boucle enchaîne `PeekMessage` et `steady_clock::now()` sans jamais dormir, y compris fenêtre réduite.
- **Piste :** attendre le temps restant avec `MsgWaitForMultipleObjects(..., QS_ALLINPUT)` et `timeBeginPeriod(1)` / `timeEndPeriod(1)` pour la précision.

### Textes GDI+ redessinés à chaque image
- **Où :** `UI/UIText.cpp` (`Update`) → `UI/TextRenderer.cpp` (`Write`) ; appels dans `UI/UIManager.cpp` (`UpdateUI`).
- **Problème :** écran de fin (2 textures 700×100), compte à rebours, vitesse, bouton plein écran : le texte est redessiné et renvoyé au GPU même s'il n'a pas changé.
- **Piste :** `if (str == text) return;` dans `UIText::Update` ; mémoriser la couleur dans `ChangeBrushColor` et ne redessiner que si elle change.

### Objets cachés derrière la courbure de la planète
- **Où :** `MeshObject/MeshObject.cpp` (`Draw`, `DrawShadowMap`), `Camera/CameraManager`.
- **Problème :** seul le frustum est testé ; avec `FAR_PLANE` = 800, la plupart des arbres et maisons du frustum sont sous l'horizon mais sont dessinés (et dans les ombres).
- **Piste :** test d'horizon sur la sphère : écarter l'objet si la distance caméra–objet dépasse la somme des distances à l'horizon de la caméra et du haut de l'objet. Vérifier le rendu près des montagnes.

### Instancing
- Dessiner les objets répétés (arbres, sapins, bottes, maisons) en un seul appel par modèle.

## Rendu

### Textures de l'interface affichées trop sombres
- **Où :** `Utils/DXCreate.h` (`DDSTexture`).
- **Problème :** 18 `.dds` de l'interface (`bar`, `car`, `skull`, `speed`, `Sound*`, `Fumee2`…) sont en `B8G8R8A8_UNORM_SRGB` ; la chaîne d'affichage est en UNORM, donc elles sont converties en linéaire et affichées plus sombres.
- **Piste :** charger avec `DDS_LOADER_IGNORE_SRGB` (comme `DDSTextureCube`). Change l'apparence : comparer avec les images sources.

### Compteur de vitesse
- **Où :** `UI/UIManager.cpp` (`SpeedPanel`, `SpeedArrow`), `UI/SpriteRenderer.cpp` (`Rotate`, bloc commenté).
- **Problème :** créé et tourné à chaque image, mais jamais affiché.

## Gameplay

### Le score dépend du nombre d'images par seconde
- **Où :** `Core/WindowsEngine.cpp` (`Animation`), `PhysX/PhysXManager.cpp` (`StepPhysics`), `Space/SpaceManager.cpp` (`MoveStorm`), `Space/Biome.cpp` (`Update`), `Gameplay/BonusMalusManager.cpp` (durées en images).
- **Problème :** le jeu avance d'un pas fixe par image affichée, mais le chrono compte le temps réel. À 50 images/s, la tempête va 17 % moins vite et le temps de survie est gonflé.
- **Piste :** boucle à pas fixe (accumuler le temps écoulé, simuler par pas de `FRAME_INTERVAL`, au plus quelques pas par image), ou chrono basé sur le nombre de pas simulés.
