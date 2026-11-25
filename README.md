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
   `--windowed`), host fill, engine memory block + `abyssal_engine_create()`.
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

## Layout

```
bin/   main.exe + runtime DLLs (generated, gitignored)
etc/   config.ini            engine contract INI, rewritten by the launcher
res/
  launcher/css, images, fonts   demo launcher theme (tracked)
  launcher/locales              launcher translations (.mo, copied at build)
  locales/<lang>/LC_MESSAGES    demo translations messages.mo (built from src/locales/*.po)
  shaders/                      engine SPIR-V shaders (.spv, copied at build)
src/   sources and headers (main.c, main.h), locales/<lang>.po
obj/ lib/ tst/   build layout
bld/  Makefile_game, Makefile_resources, Makefile_dlls, Makefile_locales
```

The launcher theme (gothic CSS, button/background images, fonts such as
`AbyssalGothicTextura.otf`) was originally the 01 game skin; GIMP `.xcf` sources
were dropped for this demo (runtime PNGs kept).

The launcher loads every `res/launcher/css/*.css` in alphabetical order (later
files win at equal priority): `about_window.css`, `app_window.css`,
`config_window.css` (one per launcher window), then `global.css`.

## Build (Windows, MSYS2 UCRT64, from git-bash)

Prerequisites, installed in `C:/msys64/usr/local`: `c_utils`, `vulkan_utils`,
`inih`, `sqlite`, then the Abyssal libraries (engine, PC platform, launcher):

```bash
(cd ../../abyssal-engine/engine        && ./build_win.sh && ./build_win.sh install)
(cd ../../abyssal-engine/platform/glfw && ./build_win.sh && ./build_win.sh install)
(cd ../../abyssal-engine/launcher      && ./build_win.sh && ./build_win.sh install)
./build_win.sh            # bin/main.exe + res/shaders + res/launcher/locales + bin/*.dll
./build_win.sh rebuild
```

`build_win.sh` overrides the include/library flags with `C:/msys64/usr/local`
paths. Public headers are `<abyssal_engine/engine.h>` and
`<abyssal_platform_glfw/platform_glfw.h>`.

For a staged engine/platform install while the launcher still lives under
`/usr/local`, override `ENGINE_PREFIX` / `LAUNCHER_PREFIX` (they default to
`PREFIX`).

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
