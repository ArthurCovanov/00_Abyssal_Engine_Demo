/**
 * @file    main.h
 * @brief   App identity and runtime layout of Abyssal Engine Demo.
 *
 * @par Français
 *          Identité de la démo et organisation des fichiers à l'exécution.
 *
 * Naming: ABYSM_* macros from the 01 game template are DEMO_* here.
 */

#ifndef DEMO_MAIN_H
#define DEMO_MAIN_H

#define DEMO_TITLE   "Abyssal Engine Demo"
#define DEMO_VERSION "demo-0.1"
#define DEMO_FOOTER  "\xC2\xA9 Abyssal Graphics"

/* Launcher "About" window texts (app-owned; website/X left to the launcher default "—"). */
#define DEMO_ABOUT_DEVELOPER "Abyssal Graphics"
#define DEMO_ABOUT_NOTES     "Reference demo of the Abyssal Engine (RGB triangle)"

/* Paths relative to the app root (parent of bin/) / Chemins relatifs à la racine */
#define DEMO_CONFIG_PATH    "etc/config.ini"   /**< Engine contract INI. */
#define DEMO_RESOURCES_DIR  "res"              /**< App resources root. */
#define DEMO_SHADERS_DIR    DEMO_RESOURCES_DIR "/shaders"  /**< App SPIR-V (bld/Makefile_shaders SHADERS_DIR). */
#define DEMO_VERTEX_SHADER_PATH   DEMO_SHADERS_DIR "/triangle.vert.spv" /**< From src/shaders/triangle.vert. */
#define DEMO_FRAGMENT_SHADER_PATH DEMO_SHADERS_DIR "/base.frag.spv"     /**< From src/shaders/base.frag. */
#define DEMO_SHADER_COUNT 2 /**< Vertex + fragment: one shader description each. */
#define DEMO_THEME_DIR      "res/launcher"     /**< Launcher skin: css/, images/, fonts/. */
#define DEMO_LOCALES_DIR    "res/launcher/locales" /**< Launcher translations (.mo). */

/** Maximum number of GPUs passed to the launcher. / Nombre max de GPU. */
#define DEMO_MAX_GPUS 16

#endif /* DEMO_MAIN_H */
