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

/* Paths relative to the app root (parent of bin/) / Chemins relatifs à la racine */
#define DEMO_CONFIG_PATH    "etc/config.ini"   /**< Engine contract INI. */
#define DEMO_RESOURCES_DIR  "res"              /**< Engine resources (res/shaders/ SPIR-V). */
#define DEMO_THEME_DIR      "res/launcher"     /**< Launcher skin: css/, images/, fonts/. */
#define DEMO_LOCALES_DIR    "res/launcher/locales" /**< Launcher translations (.mo). */

/** Maximum number of GPUs passed to the launcher. / Nombre max de GPU. */
#define DEMO_MAX_GPUS 16

#endif /* DEMO_MAIN_H */
