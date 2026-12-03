# 00 - Abyssal Engine Demo

Reference demo app for the Abyssal Engine. Hosts the triangle and other engine
demos. Links three libraries:

* **libabyssal_launcher** (`../../abyssal-engine/launcher`): GTK4 launcher
  (GPU / language / options), shown modally in the demo process;
* **libabyssal_platform_glfw** (`../../abyssal-engine/platform/glfw`): PC
  runtime — GLFW window, Vulkan surface host, event loop, INI/CLI settings;
* **libabyssal_engine** (`../../abyssal-engine/engine`): passive frame API
  (fixed-step scheduler + Vulkan renderer + command encoder; the RGB triangle and
  its simulation are this application's code, `src/triangle_scene.c`).

> **Français** : application de démonstration de référence pour Abyssal Engine.
> Au démarrage la démo affiche le lanceur (bibliothèque GTK4) puis, sur « Play »,
> charge le runtime PC et le moteur frame-par-frame dans le même processus avec
> la configuration validée et ouvre la fenêtre GLFW avec le triangle Vulkan.
> `--no-launcher` saute le lanceur.

This app was bootstrapped from `apps/01_Abysm_Labyrinth_of_Despair`
(`agent/devl/phase-b-impl`) as a new independent git repository (no shared
history). Product macros use the `DEMO_*` prefix (was `ABYSM_*` in 01). The
game app 01 is left untouched.

## Startup sequence

`src/main.c`:

1. App root = parent of the directory holding `bin/main.exe`; every relative
   path (`etc/`, `res/`) is resolved from there, whatever the caller's
   directory.
2. Unless `--no-launcher`: the GPUs are enumerated with
   `abyssal_engine_list_gpus()` (no window), then `abyssal_launcher_run()` shows
   the launcher with the demo theme (`res/launcher`), title and footer.
   *Quit* (button, Escape, window closed) ends the program (exit 0); *Options >
   Save* writes `etc/config.ini`; *Play* returns to the demo.
   The launcher never starts a separate engine process.
3. `chdir` to the app root, `abyssal_platform_glfw_load_settings()` (defaults <
   INI < CLI overrides), platform init (window title, fullscreen unless
   `--windowed`), host fill, `abyssal_engine_create()` (engine API v9: default
   host allocator, no memory block).
4. `abyssal_platform_glfw_run()`: poll events → `abyssal_engine_frame` until
   quit or `--max-frames`, optional `--stats` summary; then
   `abyssal_engine_destroy()` before `abyssal_platform_glfw_shutdown()`.

## Command line

```
bin/main.exe [--no-launcher] [--max-frames N] [--launcher-autoplay[=ms]]
             [--config <path>] [--windowed] [--stats] [--no-audio] [--list-gpus] [--help]
             [engine overrides: --gpu-id=VVVV:DDDD --gpu-instance=N --gpu=<name>
              --gpu-calculation=0|1 --debug[=0|1]]
```

The language is `[locales] lang` of `etc/config.ini`, chosen and read by the
launcher; the demo reads it itself when it gets texts (`src/locales/`). The
engine has no language concept and no `--lang` option.

* `--no-launcher`: skip step 2 (non-interactive runs, CI).
* `--max-frames N`: stop the render loop after N frames, clean exit (tests).
* `--launcher-autoplay[=ms]`: test hook — after the launcher is shown, take the
  same path as clicking Play after `ms` milliseconds (default 500 if bare flag).
  Off by default. Used to automate launcher→engine without a mouse click.
* `--config`: relative to the caller's directory; default `<app>/etc/config.ini`.
* `--windowed`: open a 1280x720 resizable window instead of fullscreen.
* `--stats`: print the platform run summary when the engine stops.
* `--no-audio`: run the engine mixer without an audio device (silent, same simulation).

Sound (Mission 0009): the app opens the engine mixer and the OpenAL device with `abyssal_platform_glfw_audio_start`
after `abyssal_engine_create` and stops it before `abyssal_engine_destroy`. The scene loads `res/audio/sword.ogg`
(copy of the engine fixture), plays it once plus a low-pitched loop at the first step, again on Enter (panned with
the colour), and pauses / resumes the loop with Space. When the engine stops it prints the device and mixer
counters (`Audio: device=... voices started=... ended=...`).
* `--list-gpus`: print GPUs via `abyssal_platform_glfw_print_gpus` and exit.
* Engine overrides follow `../../abyssal-engine/docs/engine-contract.md`.
* Exit codes: 0 success / quit, 1 runtime failure, 2 command-line error.

## How it runs

> **Français** : comment l'application s'exécute, de `main()` à la sortie.

1. `main()` (src/main.c) analyse la ligne de commande (`parse_args`) : les
   options de l'application (`--no-launcher`, `--max-frames N`, `--windowed`,
   `--stats`, `--list-gpus`, `--help/-h`, `--config <path>`,
   `--launcher-autoplay[=ms]`) sont consommées ici ; tout le reste est transmis
   en tant qu'options moteur à `abyssal_platform_glfw_load_settings()`
   (défauts < `etc/config.ini` < ligne de commande ; cf. abyssal-engine
   docs/engine-contract.md §4). Erreur de ligne de commande : sortie 2 ;
   `--help` : sortie 0 ; `--list-gpus` affiche les GPU via
   `abyssal_platform_glfw_print_gpus()` et quitte.
2. Sauf `--no-launcher` : `abyssal_engine_list_gpus()` énumère les GPU Vulkan
   (aucune fenêtre), puis `abyssal_launcher_run()` affiche le lanceur GTK4,
   modale, dans ce même processus avec le thème de la démo. "Quit" termine le
   programme (sortie 0) ; "Play" continue. Le lanceur ne lance jamais de
   processus moteur séparé.
3. `app_run_start()` construit la configuration du moteur : `chdir` à la racine,
   `abyssal_platform_glfw_load_settings()`, `abyssal_platform_glfw_init()`,
   `abyssal_platform_glfw_fill_host()`, et `abyssal_engine_create()` qui
   alloue l'état central et invoque le rappel d'initialisation de l'application
   (`config.app.init`), lequel charge les shaders SPIR-V depuis `res/shaders`
   et crée le pipeline graphique de l'application (via `triangle_scene`).
4. `abyssal_platform_glfw_run()` possède la boucle : l'hôte plateforme appelle
   `abyssal_engine_frame(now_ns, ...)` une fois par image. À l'intérieur :
   les événements sont traités (Escape demande l'arrêt via
   `abyssal_engine_request_quit`), la simulation avance de 0..N pas fixes
   (appelant la mise à jour de la scène avec les entrées du pas), puis
   l'image est acquise et le rendu (`scene_render`) est appelé pour enregistrer
   une passe (effacement avec la couleur de la scène, liaison du pipeline,
   push constants `{angle, aspect}`, dessin de 3 sommets) avant de soumettre
   et présenter. Les images ignorées (minimisées, sans surface) n'appellent
   pas le rendu.
5. Arrêt : `abyssal_engine_destroy()` appelle le rappel de fermeture de la
   scène (`triangle_scene` shutdown : destruction du pipeline, affichage de
   'Scene: steps=... state_hash=... render_errors=...') avant que le moteur
   ne libère ses objets GPU ; puis `abyssal_platform_glfw_shutdown()` et
   `app_run_cleanup()` libèrent le reste, et `main` retourne le statut.

Qui possède quoi : l'hôte plateforme possède la fenêtre, la surface Vulkan,
la boucle d'événements et l'horloge monotone ; le moteur est passif (appelé
une fois par image par l'hôte, même thread, il n'a ni simulation ni dessin
propres depuis l'API v10) ; l'application contrôle la ligne de commande, la
configuration, le choix fenêtré / plein écran et possède sa scène
(`src/triangle_scene.c` : simulation à pas fixe, code des shaders, pipeline
graphique, commandes de dessin), donnée au moteur sous forme de callbacks
(`config.app`). Elle n'utilise pas `abyssal_platform_glfw_run_app` (son lanceur
et ses options passent avant le moteur) mais `config.app` +
`abyssal_platform_glfw_run`, le même mode piloté par le moteur.

```text
                 ┌──────────┐
                 │   main   │
                 └────┬─────┘
                      ▼
              ┌─────────────┐
              │ parse_args  │── options moteur → load_settings
              └──────┬──────┘
                     ▼
              ┌─────────────┐   sauf --no-launcher
              │  launcher   │── abyssal_launcher_run (modale, même processus)
              └──────┬──────┘
                     ▼
         ┌──────────────────────┐
         │  app_run_start       │── load_settings, config.app = scène
         │  platform init       │── platform init, fill_host
         │  engine create       │── engine_create → scène init (pipeline)
         └──────────┬───────────┘
                    ▼
         ┌──────────────────────┐  boucle de l'hôte plateforme
         │ platform run loop    │── poll_events → engine_frame(now) → update/render
         │  (chaque image)      │    jusqu'à quit / --max-frames
         └──────────┬───────────┘
                    ▼
         ┌──────────────────────┐
         │ engine_destroy       │── engine_destroy → scène shutdown
         │ platform shutdown    │── platform_glfw_shutdown
         │ app cleanup          │── app_run_cleanup
         └──────────┬───────────┘
                    ▼
                 exit 0/1/2
```

## Layout

```
bin/   main.exe + runtime DLLs (generated, gitignored)
etc/   config.ini            engine contract INI, rewritten by the launcher
res/
  launcher/css, images          demo launcher theme: plain grey box + demo.png (tracked)
  launcher/locales              launcher translations (.mo, copied at build from the launcher install)
  locales/<lang>/LC_MESSAGES    demo translations messages.mo (built from src/locales/*.po)
  shaders/                      SPIR-V compiled from src/shaders at build (generated, gitignored)
src/   sources and headers (main.c, main.h, triangle_scene.c/.h: the scene), locales/<lang>.po
  shaders/                      GLSL sources (tracked)
obj/ lib/ tst/   build layout
bld/  Makefile_game, Makefile_shaders, Makefile_resources, Makefile_dlls, Makefile_locales
```

The launcher theme is deliberately plain so the app reads as a demonstration: grey
box, stock GTK widgets (launcher built-in look), no custom font, and one image
unique to this demo (`res/launcher/images/demo.png`, an RGB triangle). The
game-style skin (knight, gothic font, button art) belongs to
`apps/01_Abysm_Labyrinth_of_Despair`. Each app owns its launcher assets
(`res/launcher/css|images|fonts`) and its launcher texts (title, footer, About
fields in `src/main.h`), passed through `AbyssalLauncherOptions`.

The launcher loads every `res/launcher/css/*.css` in alphabetical order (later
files win at equal priority): `about_window.css`, `app_window.css`,
`config_window.css` (one per launcher window).

## Build (Windows, MSYS2 UCRT64, from git-bash)

Prerequisites, installed in `C:/msys64/usr/local`: `c_utils`, `vulkan_utils`,
`inih`, `sqlite`, `glslangValidator` (MSYS2 package `mingw-w64-ucrt-x86_64-glslang`),
then the Abyssal libraries (engine, PC platform, launcher):

```bash
(cd ../../abyssal-engine/engine        && ./build_win.sh && ./build_win.sh install)
(cd ../../abyssal-engine/platform/glfw && ./build_win.sh && ./build_win.sh install)
(cd ../../abyssal-engine/launcher      && ./build_win.sh && ./build_win.sh install)
./build_win.sh            # bin/main.exe + res/shaders + res/launcher/locales + bin/*.dll
./build_win.sh rebuild
```

`build` = link `bin/main.exe`, then `shaders` (`bld/Makefile_shaders`:
`glslangValidator -V src/shaders/<name> -o res/shaders/<name>.spv`), `resources`
(copy the launcher translations from `share/abyssal_launcher/res/launcher/locales`),
`locales` and `dlls`. `build_win.sh` overrides the include/library flags with
`C:/msys64/usr/local` paths. Public headers are `<abyssal_engine/engine.h>` and
`<abyssal_platform_glfw/platform_glfw.h>`. For a staged install, override
`LAUNCHER_PREFIX` (defaults to `PREFIX`).

## Shaders

The demo owns its shader code; the engine owns the Vulkan pipeline; the
platform reads files (the engine does no file IO):

* `src/shaders/triangle.vert`, `src/shaders/base.frag`: GLSL sources (tracked),
  compiled at build time to `res/shaders/*.spv` (generated, gitignored).
* `src/triangle_scene.c` reads them with `abyssal_platform_glfw_load_shaders` and
  creates the graphics pipeline in the scene init callback invoked by
  `abyssal_engine_create` (`config.app.init`), using `abyssal_engine_create_graphics_pipeline`.
  The engine has no built-in pipeline or drawing since API v10 (`abyssal_engine_config.graphics_pipeline`
  no longer exists).
* The pipeline uses one push constant range (VERTEX stage, offset 0, 8 bytes
  `{float angle; float aspect;}`), default states and one swapchain colour attachment.
* The shaders must follow the "INTERFACE CONTRACT of the graphics pipeline" of
  `<abyssal_engine/engine.h>`: no vertex buffer (positions from
  `gl_VertexIndex`, 3 vertices per frame), push constants
  `{float angle; float aspect;}` in the vertex stage, one colour output at
  location 0.

## Run

```bash
./bin/main.exe --no-launcher --windowed --max-frames 120
./bin/main.exe --launcher-autoplay --windowed --max-frames 3
./launch.sh                 # PATH += lib/dll, then bin/main
```

## Identity rename map (from 01)

| 01 (Abysm game) | 00 (this demo) |
|-----------------|----------------|
| `ABYSM_*` macros | `DEMO_*` |
| Title "Abysm: Labyrinth of Despair" | "Abyssal Engine Demo" |
| version `alpha-0.1` | `demo-0.1` |
| comments / README / .po headers | demo wording |
| GIMP `.xcf` button sources | excluded |

---

## Graphe des dépendances internes

Voir [`graph.md`](graph.md) : code de cette application uniquement. Le moteur, la
plateforme PC et le launcher sont des bibliothèques liées (limites d'interface),
pas des noeuds internes.
