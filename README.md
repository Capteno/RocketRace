# RocketRace

Jeu de course en DirectX 11 / C++20 sur une planète (PhysX pour la physique, FMOD pour le son).

## Prérequis

- Windows 10 ou 11, carte graphique compatible DirectX 11
- Visual Studio 2026 avec la charge de travail « Développement Desktop en C++ » (outils v145, SDK Windows 10/11)

Toutes les bibliothèques (PhysX, FMOD, Effects11, ImGui, DirectXTex, RapidJSON) sont fournies dans `ThirdParty/`.

## Compiler et lancer

1. Ouvrir `RocketRace.sln`, choisir `Debug` ou `Release` en `x64`.
2. Compiler : l'exe et les DLL sont produits dans `Binaries/<Configuration>/`.
3. Lancer depuis Visual Studio (F5) : le dossier de travail est `Game/`, où se trouve `Data/`.

En ligne de commande :

```
MSBuild RocketRace.sln -p:Configuration=Release -p:Platform=x64
```

## Créer une version à distribuer

```
powershell -ExecutionPolicy Bypass -File Tools/Package.ps1
```

Produit `Package/RocketRace/` (exe, DLL, runtime Visual C++, shaders, `Data/`) et `Package/RocketRace.zip`, prêt à envoyer.
Options : `-NoBuild` (réutilise le build Release existant), `-NoZip`.

## Organisation du dépôt

```
RocketRace.sln
Tools/Package.ps1        création du zip distribuable
ThirdParty/              bibliothèques externes
Game/
  RocketRace.vcxproj
  Source/                code C++ (un dossier par module : Audio, Camera, Core, Device, Effects, ...)
  Shaders/               effets HLSL (.fx), compilés en .cso dans Binaries/<Configuration>/Shaders
  Icons/                 icône de l'exe
  Data/                  ce que le jeu charge à l'exécution, copié tel quel dans le zip
    Models/  Textures/  Audio/Banks/  Audio/Music/  Fonts/
Assets/                  sources des assets, jamais distribuées
  Models/                fichiers Blender (masterChaud, masterFroid, ...), modèles d'origine, scriptBlender.py
  FMOD/                  projet FMOD Studio (Build → Game/Data/Audio/Banks)
```

Les fichiers écrits par le jeu sont dans le dossier `UserData\`, à côté de `RocketRace.exe` :
`save.bin` (meilleur score), `imgui.ini` et `Cache/` (meshes et collisions PhysX précalculés,
régénérés automatiquement quand un modèle change ; on peut supprimer ce dossier sans risque).

## Contrôles (QWERTY ou AZERTY)

| Touche | Action |
|---|---|
| W (Z en AZERTY) | Avancer |
| A (Q en AZERTY) | Reculer |
| D / S | Tourner à droite / à gauche |
| Espace | Redresser le véhicule |
| Échap (ou bouton pause en haut à droite) | Pause (réglage du volume dans le menu) |
| Alt+Entrée | Plein écran |
| R / E | Allumer ou éteindre la radio / changer de station |
| C | Klaxon |
| V | Caméra du véhicule (alterne FPS et TPS) |
| B | Caméra arrière |
| 1 | Effet pixélisation (6 s) |
| 2 | Effet couleur arc-en-ciel (6 s) |
| 3 | Effet nuit (6 s) |
| 4 | Effet redimensionnement (6 s) |
| 5 | Effet turbo (6 s) |

## Effets graphiques

| Effet | Utilisation |
|---|---|
| Transparence (1) | Tempête, particules du pot d'échappement |
| Texture masking (1) | Masque sur la shadow map : informations lumineuses dans le tunnel |
| Shadow map (2) | Toutes les lumières |
| Radial blur (1) | Turbo, effet arc-en-ciel |
| Bloom (2) | Phares avant et arrière pendant l'effet nuit |
| FXAA (3) | En permanence |
