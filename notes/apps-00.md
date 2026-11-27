# Notes — `apps-00`

*Consolidé depuis les notes de `.obsidian/` (déplacées à la racine du coffre).*


---
## README

# Vault Obsidian — `apps/00_Abyssal_Engine_Demo`

Bienvenue dans le vault Obsidian de **00_Abyssal_Engine_Demo**, la démonstration de référence du moteur Abyssal.

## À propos de ce dossier

`apps/00_Abyssal_Engine_Demo` est une **application hôte** qui illustre l'utilisation de `libabyssal_engine` + `libabyssal_platform_glfw` (et optionnellement `libabyssal_launcher`). Elle affiche un triangle Vulkan piloté par le moteur frame par frame.

C'est une application indépendante du moteur : elle **lie** les bibliothèques, elle ne contient pas le moteur.

## Notes du vault

- « README du dossier » (voir la section de cette note consolidée) — index de ce vault et contenu du dossier
- « Fonctionnement » (voir la section de cette note consolidée) — séquence de démarrage de la démo (launcher, fenêtre, moteur, frame loop, teardown)
- « Architecture » (voir la section de cette note consolidée) — dépendances vers engine / platform / launcher
- « IDEA » (voir la section de cette note consolidée) — intention de cette démo de référence

## Liens vers le workspace

- [Workspace principal (vault racine)](../../../.obsidian/Abyssal Engine/README.md)
- [Moteur](../../abyssal-engine/engine/README.md)
- [Runtime PC](../../abyssal-engine/platform/glfw/README.md)
- [Lanceur](../../abyssal-engine/launcher/README.md)
- [Contrat externe (INI / CLI)](../../abyssal-engine/docs/engine-contract.md)

## Graph de dépendances internes

Voir le dossier `graphify-out/` à côté : `/graphify` scoped sur cette app uniquement (moteur, plateforme et launcher sont des bibliothèques liées, non graphées en interne).


---
## Architecture

# Architecture — `apps/00_Abyssal_Engine_Demo`

```text
src/main.c  (point d'entrée : jeu_options, démarrage)
src/main.h  (constantes DEMO_*)
src/shaders/  (triangle.vert, base.frag, GLSL suivi)

        | lie / utilise
┌───────┴───────┐
│               │
libabyssal_engine   libabyssal_platform_glfw   libabyssal_launcher
(moteur Vulkan)     (runtime PC GLFW)          (lanceur GTK4 optionnel)
```

## Dépendances (bibliothèques liées, non graphées en interne)

- `abyssal-engine/engine` : création/destruction moteur, frame, liste GPU (`<abyssal_engine/engine.h>`)
- `abyssal-engine/platform/glfw` : fenêtre, paramètres, shaders, boucle (`<abyssal_platform_glfw/platform_glfw.h>`)
- `abyssal-engine/launcher` : lanceur GTK4 optionnel (`<abyssal_launcher_api.h>`)

## Limites externes (non graphées)

GLFW, Vulkan, GTK4.

## Build

Les shaders GLSL de `src/shaders/` sont compilés en `res/shaders/*.spv` par `glslangValidator` (fichiers générés, gitignoré). L'exécutable `bin/main.exe` est produit par le `Makefile` / `build_win.sh` du dossier.


---
## Fonctionnement

# Fonctionnement — `apps/00_Abyssal_Engine_Demo`

Ce document décrit le **fonctionnement réel** de la démo PC, tel qu'implémenté dans `src/main.c`.

## Séquence de démarrage

1. **Racine de l'app** : répertoire parent de celui contenant l'exécutable (`bin/main.exe`). Tous les chemins relatifs (`etc/`, `res/`) sont résolus depuis là.
2. **Parsing des arguments** : `--no-launcher`, `--max-frames N`, `--launcher-autoplay[=ms]`, `--config <path>`, `--windowed`, `--stats`, `--list-gpus`, `--help` ; le reste est transmis comme overrides moteur.
3. **`--list-gpus`** : affiche les GPU via `abyssal_platform_glfw_print_gpus()` et quitte (code 0).
4. **Lanceur** (sauf `--no-launcher`) : énumère les GPU (`abyssal_engine_list_gpus`) et affiche le lanceur GTK4. Quit arrête le programme ; Play continue.
5. **`chdir`** à la racine de l'app.
6. **Paramètres** : `abyssal_platform_glfw_load_settings()` (défauts < `etc/config.ini` < CLI).
7. **Shaders** : `abyssal_platform_glfw_load_shaders()` lit `res/shaders/*.spv` (compilés depuis `src/shaders/` par `glslangValidator`).
8. **Fenêtre** : `abyssal_platform_glfw_init()` ouvre la fenêtre GLFW (plein écran par défaut) et met en file `SURFACE_CREATED`.
9. **Moteur** : `abyssal_engine_create()` alloue l'état central, copie les descriptions de shaders et le pipeline graphique.
10. **Boucle** : `abyssal_platform_glfw_run()` boucle `poll_events` → `abyssal_engine_frame` jusqu'à quit / `--max-frames`.
11. **Teardown** : `abyssal_engine_destroy()` (fenêtre encore ouverte), puis `abyssal_platform_glfw_shutdown()`.

## Codes de sortie

- `0` : succès / quit
- `1` : échec runtime
- `2` : erreur de ligne de commande

## Possession des shaders

L'application possède le code shader (GLSL suivi sous `src/shaders/`, compilé à `res/shaders/*.spv`). Le moteur possède le pipeline Vulkan construit à partir des descriptions. La plateforme lit les fichiers (le moteur ne fait aucun file IO).

## Constantes du jeu (`src/main.h`)

Préfixe `DEMO_*` : `DEMO_TITLE`, `DEMO_VERSION`, `DEMO_CONFIG_PATH`, `DEMO_THEME_DIR`, `DEMO_LOCALES_DIR`, `DEMO_MAX_GPUS`, `DEMO_VERTEX_SHADER_PATH`, `DEMO_FRAGMENT_SHADER_PATH`, `DEMO_SHADERS_DIR`, `DEMO_DEFAULT_AUTOPLAY_MS`.


---
## IDEA

# IDEA — `apps/00_Abyssal_Engine_Demo`

Intention de cette démo : servir d'**application de référence** montrant comment un jeu utilise le moteur Abyssal en tant que bibliothèque passive.

## Principes

- La démo est un hôte qui possède ses shaders et décrit son pipeline ; le moteur construit et possède les objets Vulkan.
- Le lanceur GTK4 est optionnel (`--no-launcher` pour les runs non interactifs / CI).
- Chaque constante du jeu utilise le préfixe `DEMO_*` pour distinguer cette démo du jeu `01_Abysm_Labyrinth_of_Despair`.
- La démo ne modifie pas le moteur : elle illustre l'API publique telle quelle.

## Statut

Première application de référence, construite sur le socle `engine` + `platform/glfw` + `launcher` (phase B, API v9).

