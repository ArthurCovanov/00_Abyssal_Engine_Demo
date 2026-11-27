# 00 - Abyssal Engine Demo

Reference demo app for the Abyssal Engine. Hosts the triangle and other engine
demos. Links three libraries:

* **libabyssal_launcher** (`../../abyssal-engine/launcher`): GTK4 launcher
  (GPU / language / options), shown modally in the demo process;
* **libabyssal_platform_glfw** (`../../abyssal-engine/platform/glfw`): PC
  runtime — GLFW window, Vulkan surface host, event loop, INI/CLI settings;
* **libabyssal_engine** (`../../abyssal-engine/engine`): passive frame API
  (simulation + Vulkan renderer; currently the RGB triangle).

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
             [--config <path>] [--windowed] [--stats] [--list-gpus] [--help]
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
3. `app_run_start()` construit la configuration du moteur : `chdir` à la racine
   de l'application, `abyssal_platform_glfw_load_settings()` résout les
   réglages (INI + surcharges CLI), `abyssal_platform_glfw_load_shaders()`
   lit les shaders SPIR-V de l'application (`res/shaders`, construits à partir
   de `src/shaders` ; le moteur ne fait aucune E/S fichier),
   `abyssal_platform_glfw_init()` ouvre le runtime PC (fenêtre GLFW +
   hôte de surface Vulkan),
   `abyssal_platform_glfw_fill_host()` renseigne les rappels de l'hôte du
   moteur (création de la surface via `glfwCreateWindowSurface` ;
   `present`/`log` NULL : le moteur présente lui-même dans l'image), et
   `abyssal_engine_create()` copie les réglages, la description du pipeline
   graphique et les shaders dans sa propre mémoire et alloue son état central
   (allocateur hôte par défaut du moteur car `ecfg.allocator` est à zéro) ; les
   objets Vulkan sont construits à la première `ABYSSAL_EV_SURFACE_CREATED`.
   Les tampons de shader de l'application sont libérés juste après la création
   (copie profonde par le moteur).
4. `abyssal_platform_glfw_run()` possède la boucle aujourd'hui : c'est
   l'hôte plateforme, pas le moteur, et pas un thread du moteur. Sur le thread
   principal de l'application, jusqu'à la demande de sortie, `--max-frames`
   ou une erreur, il répète `abyssal_platform_glfw_poll_events()` (fermeture
   de la fenêtre → `ABYSSAL_EV_QUIT` ; changement de taille de la surface →
   `ABYSSAL_EV_SURFACE_RESIZED`, `0x0` si minimisée) puis
   `abyssal_engine_frame(now_ns, ...)` une fois par image affichée. Dans
   l'appel : les événements sont appliqués, la simulation avance à pas fixe
   (0 .. `max_steps_per_frame` étapes), une image est rendue et présentée
   (`host->present` est NULL, donc le moteur présente avec
   `vkQueuePresentKHR`). Aucune allocation en état stable.
5. Arrêt : `abyssal_engine_destroy()` (objets GPU, pipelines et état central
   du moteur, appelé tant que la fenêtre native existe),
   `abyssal_platform_glfw_shutdown()` (fenêtre + `glfwTerminate`), puis
   `app_run_cleanup()` libère les ressources restantes de l'application ;
   `main` retourne le statut (0 = succès/sortie, 1 = échec à l'exécution,
   2 = erreur de ligne de commande).

Qui possède quoi : l'hôte plateforme possède la fenêtre, la surface Vulkan,
la boucle d'événements et l'horloge monotone ; le moteur est passif (appelé
une fois par image par l'hôte, même thread) ; l'application contrôle la
ligne de commande, la configuration, le code des shaders, la description du
pipeline graphique et le choix fenêtré / plein écran.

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
         │  app_run_start       │── load_settings, load_shaders
         │  platform init       │── platform init, fill_host
         │  engine create       │── engine_create (copie tout)
         └──────────┬───────────┘
                    ▼
         ┌──────────────────────┐  boucle de l'hôte plateforme
         │ platform run loop    │── poll_events → engine_frame(now)
         │  (chaque image)      │    jusqu'à quit / --max-frames
         └──────────┬───────────┘
                    ▼
         ┌──────────────────────┐
         │ engine_destroy       │── engine_destroy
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
src/   sources and headers (main.c, main.h), locales/<lang>.po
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
* `src/main.c` reads them with `abyssal_platform_glfw_load_shaders` into one
  shader description per file (`abyssal_engine_shader_desc`: stage, SPIR-V code,
  entry point `"main"`), from the table `DEMO_SHADER_FILES` (paths
  `DEMO_VERTEX_SHADER_PATH` / `DEMO_FRAGMENT_SHADER_PATH` in `src/main.h`,
  relative to the app root). The descriptions go to the graphics pipeline
  description of the config (engine API v8: `abyssal_engine_config.graphics_pipeline`,
  `shaders` and `shader_count`); the code is freed right after `abyssal_engine_create` (the
  engine keeps its own copy and builds the pipeline from it). A missing file
  ends the run with exit code 1.
* The app also describes the pipeline layout of its shaders in
  `graphics_pipeline.layout` (engine API v5): one push constant
  range (`DEMO_PUSH_RANGES`), VERTEX stage, offset 0, 8 bytes (`angle`,
  `aspect`), no descriptor set. The engine copies it at create.
* It leaves `graphics_pipeline.vertex_input` (engine API v6: vertex buffer
  bindings + attributes) zero: no vertex input, the vertex shader uses
  `gl_VertexIndex` only.
* It leaves `graphics_pipeline.state` (engine API v7: topology,
  rasterization, depth test, blending, multisampling) zero: the default states
  (triangle list, fill, back-face culling, clockwise, no depth test, no blending).
* It leaves `graphics_pipeline.attachments` zero (one swapchain colour
  attachment) and creates no pipeline at run time (engine API v8 allows it, but
  nothing would draw it before the draw API); `config.allocator` stays zero
  (engine API v9: the engine default host allocator).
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
