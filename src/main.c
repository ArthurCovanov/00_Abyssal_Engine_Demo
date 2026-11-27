/**
 * @file    main.c
 * @brief   Abyssal Engine Demo - startup sequence.
 *
 * @details 1. resolve the app root (parent of the directory holding the
 *             executable) and use it for every relative path;
 *          2. unless --no-launcher: enumerate the GPUs with the engine
 *             library (no window), show the launcher (libabyssal_launcher,
 *             GTK4, modal, in this process) with the demo theme; Quit ends
 *             the program, Play continues;
 *          3. chdir to the app root, load engine settings (INI + overrides),
 *             read the app's SPIR-V shaders (res/shaders, built from
 *             src/shaders), open the PC runtime (libabyssal_platform_glfw:
 *             GLFW window + Vulkan surface host) and create the engine
 *             (libabyssal_engine frame API, default host allocator); the
 *             engine copies the shader code and pipeline layout and builds
 *             its pipeline from them;
 *          4. run the platform loop (poll events -> abyssal_engine_frame)
 *             until quit / --max-frames, then destroy the engine before
 *             shutting down the platform and release everything.
 *
 * @par Français
 *          Séquence de démarrage : racine du jeu, lanceur (sauf
 *          --no-launcher), puis runtime PC + moteur frame-par-frame dans le
 *          même processus avec la configuration validée (fenêtre GLFW +
 *          triangle Vulkan).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <unistd.h>
#endif

#include <abyssal_engine/engine.h>
#include <abyssal_platform_glfw/platform_glfw.h>
#include <abyssal_launcher_api.h>

#include "main.h"

/** Exit code for command-line errors (same as the engine). */
#define EXIT_USAGE 2

/**
 * @brief   Parsed command line of the demo.
 *
 * @par Français
 *          Ligne de commande analysée de la démo.
 */
typedef struct
{
	int no_launcher;          /**< --no-launcher: skip the launcher UI. */
	unsigned long max_frames; /**< --max-frames N: stop after N frames (0 = no limit). */
	unsigned auto_play_ms;    /**< --launcher-autoplay[=ms]: auto-Play after N ms (0 = off). */
	const char* config_path;  /**< --config PATH (relative to the caller's cwd), or NULL. */
	int help;                 /**< --help. */
	int list_gpus;            /**< --list-gpus. */
	int windowed;             /**< --windowed: 1280x720 window instead of fullscreen. */
	int stats;                /**< --stats: print the platform run summary. */
	int engine_argc;          /**< Engine overrides (argv[0] + contract options). */
	char** engine_argv;       /**< Owned array, strings point into argv. */
} game_options_t;

/** Default delay for bare --launcher-autoplay (no =ms). / Délai par défaut. */
#define DEMO_DEFAULT_AUTOPLAY_MS 500u

/**
 * @brief   Write the command-line usage of the demo to @p out.
 * @param[in] out     Stream to write to (stdout for --help, stderr on error).
 * @param[in] program Program name printed in the usage (may be NULL).
 *
 * @par Français
 *          Écrit l'usage de la ligne de commande de la démo sur @p out.
 *
 * Called by main on a parse error (exit 2), on --help/-h (exit 0) and for
 * --list-gpus. Application options are listed first; every other argument is
 * an engine override forwarded as-is to abyssal_platform_glfw_load_settings(),
 * which validates it (abyssal-engine docs/engine-contract.md, section 4).
 */
static void print_usage(FILE* out, const char* program)
{
	fprintf(out,
		"Usage: %s [options]\n"
		"  --no-launcher              Skip the launcher, use etc/config.ini as is\n"
		"  --max-frames N             Stop rendering after N frames (tests)\n"
		"  --launcher-autoplay[=ms]   Test hook: auto-click Play after ms (default %u)\n"
		"  --config <path>            Config file (default: <game>/etc/config.ini)\n"
		"  --windowed                 Open a 1280x720 window instead of fullscreen\n"
		"  --stats                    Print the run summary when the engine stops\n"
		"  --list-gpus                Print the GPUs and exit\n"
		"  --help                     Show this help\n"
		"Engine overrides (see abyssal-engine docs/engine-contract.md):\n"
		"  --gpu-id=VVVV:DDDD --gpu-instance=N --gpu=<name> --gpu-calculation=0|1\n"
		"  --debug[=0|1]\n",
		NULL != program ? program : "main",
		DEMO_DEFAULT_AUTOPLAY_MS);
}

/**
 * @brief   Split argv into game options and engine overrides.
 *
 * @return  0 on success, -1 on error (message on stderr).
 */
static int parse_args(int argc, char** argv, game_options_t* options)
{
	memset(options, 0, sizeof(*options));
	options->engine_argv = (char**)calloc((size_t)argc + 1, sizeof(char*));
	if(NULL == options->engine_argv)
		return -1;
	options->engine_argv[options->engine_argc++] = argv[0];

	for(int i = 1; i < argc; i++)
	{
		const char* a = argv[i];
		if(0 == strcmp(a, "--no-launcher"))
			options->no_launcher = 1;
		else if(0 == strcmp(a, "--help") || 0 == strcmp(a, "-h"))
			options->help = 1;
		else if(0 == strcmp(a, "--list-gpus"))
			options->list_gpus = 1;
		else if(0 == strcmp(a, "--windowed"))
			options->windowed = 1;
		else if(0 == strcmp(a, "--stats"))
			options->stats = 1;
		else if(0 == strcmp(a, "--max-frames") || 0 == strncmp(a, "--max-frames=", 13))
		{
			const char* value = ('=' == a[12]) ? a + 13 : ((i + 1 < argc) ? argv[++i] : NULL);
			char* end = NULL;
			if(NULL == value || '\0' == value[0] || '-' == value[0])
			{
				fprintf(stderr, "Error: --max-frames needs a positive integer.\n");
				return -1;
			}
			options->max_frames = strtoul(value, &end, 10);
			if('\0' != *end || 0 == options->max_frames)
			{
				fprintf(stderr, "Error: invalid --max-frames value '%s'.\n", value);
				return -1;
			}
		}
		else if(0 == strcmp(a, "--launcher-autoplay") || 0 == strncmp(a, "--launcher-autoplay=", 20))
		{
			if(0 == strcmp(a, "--launcher-autoplay"))
				options->auto_play_ms = DEMO_DEFAULT_AUTOPLAY_MS;
			else
			{
				const char* value = a + 20;
				char* end = NULL;
				unsigned long ms;

				if('\0' == value[0] || '-' == value[0])
				{
					fprintf(stderr, "Error: --launcher-autoplay needs a positive integer ms.\n");
					return -1;
				}
				ms = strtoul(value, &end, 10);
				if('\0' != *end || 0 == ms)
				{
					fprintf(stderr, "Error: invalid --launcher-autoplay value '%s'.\n", value);
					return -1;
				}
				options->auto_play_ms = (unsigned)ms;
			}
		}
		else if(0 == strcmp(a, "--config") || 0 == strncmp(a, "--config=", 9))
		{
			const char* value = ('=' == a[8]) ? a + 9 : ((i + 1 < argc) ? argv[++i] : NULL);
			if(NULL == value || '\0' == value[0])
			{
				fprintf(stderr, "Error: --config needs a path.\n");
				return -1;
			}
			options->config_path = value;
		}
		else
			options->engine_argv[options->engine_argc++] = argv[i]; // validated by load_settings
	}
	return 0;
}

/**
 * @brief   App root = parent of the directory holding the executable.
 *
 * @return  malloc'd path or NULL.
 */
static char* game_root(void)
{
#ifdef _WIN32
	char path[MAX_PATH];
	DWORD length = GetModuleFileNameA(NULL, path, MAX_PATH);
	if(0 == length || MAX_PATH == length)
		return NULL;
#else
	char path[4096];
	ssize_t length = readlink("/proc/self/exe", path, sizeof(path) - 1);
	if(0 >= length)
		return NULL;
	path[length] = '\0';
#endif
	for(int level = 0; level < 2; level++) // strip "main.exe", then "bin"
	{
		char* cut = NULL;
		for(char* c = path; '\0' != *c; c++)
			if('/' == *c || '\\' == *c)
				cut = c;
		if(NULL == cut)
			return NULL;
		*cut = '\0';
	}
	return strdup(path);
}

/**
 * @brief   Make @p path absolute against the current directory.
 *
 * @return  malloc'd path or NULL.
 */
static char* absolute_path(const char* path)
{
#ifdef _WIN32
	char buffer[MAX_PATH];
	DWORD length = GetFullPathNameA(path, MAX_PATH, buffer, NULL);
	if(0 == length || MAX_PATH <= length)
		return NULL;
	return strdup(buffer);
#else
	return realpath(path, NULL);
#endif
}

/**
 * @brief   Show the launcher with the GPUs reported by the engine.
 *
 * @param[in]  root         App root.
 * @param[in]  config       Config file (absolute).
 * @param[out] config_out   Receives the config validated by the user.
 * @return  AbyssalLauncherResult.
 */
static AbyssalLauncherResult run_launcher(const char* root, const char* config, char* config_out, size_t config_out_size, const char* program, unsigned auto_play_ms)
{
	abyssal_engine_gpu engineGpus[DEMO_MAX_GPUS];
	AbyssalLauncherGpu launcherGpus[DEMO_MAX_GPUS];
	size_t count = 0;

	if(RETURN_SUCCESS != abyssal_engine_list_gpus(engineGpus, DEMO_MAX_GPUS, &count))
	{
		fprintf(stderr, "Warning: GPU list unavailable, the launcher will show none.\n");
		count = 0;
	}
	if(DEMO_MAX_GPUS < count)
		count = DEMO_MAX_GPUS;
	for(size_t i = 0; i < count; i++)
	{
		launcherGpus[i].vendor_id = engineGpus[i].vendor_id;
		launcherGpus[i].device_id = engineGpus[i].device_id;
		launcherGpus[i].name = engineGpus[i].name;
	}

	AbyssalLauncherOptions options;
	abyssal_launcher_options_init(&options);
	options.base_dir = root;
	options.config_path = config;
	options.gpus = (0 < count) ? launcherGpus : NULL;
	options.gpu_count = count;
	options.program_name = program;
	options.theme_dir = DEMO_THEME_DIR;
	options.locales_dir = DEMO_LOCALES_DIR;
	options.title = DEMO_TITLE;
	options.footer_text = DEMO_FOOTER;
	options.about_developer = DEMO_ABOUT_DEVELOPER;
	options.about_notes = DEMO_ABOUT_NOTES;
	options.auto_play_ms = auto_play_ms;

	printf("Launcher: start (%zu GPU(s))", count);
	if(0 < auto_play_ms)
		printf(" auto_play_ms=%u", auto_play_ms);
	printf("\n");
	fflush(stdout);
	AbyssalLauncherResult result = abyssal_launcher_run(&options, config_out, config_out_size);
	printf("Launcher: %s\n", (ABYSSAL_LAUNCHER_PLAY == result) ? "PLAY" : ((ABYSSAL_LAUNCHER_QUIT == result) ? "QUIT" : "ERROR"));
	fflush(stdout);
	return result;
}

/**
 * @brief   Resources of one run, zero-initialised by main and released by app_run_cleanup().
 *
 * @par Français
 *          Ressources d'une exécution, mises à zéro par main et libérées par app_run_cleanup().
 */
typedef struct {
	abyssal_engine_settings settings;
	int settings_owned;
	abyssal_engine_config ecfg;
	abyssal_engine_shader_desc shaders[DEMO_SHADER_COUNT];
	int shaders_owned;
	abyssal_platform_glfw* platform;
	abyssal_engine* engine;
	char* config;
	char* root;
	char** engine_argv;
} app_run;

/**
 * @brief   Release every resource of @p run that is set (safe on a partially initialised run).
 *
 * @par Français
 *          Libère chaque ressource de @p run déjà acquise (sûr sur une exécution partiellement initialisée).
 */
static void app_run_cleanup(app_run* run)
{
	/* destroy engine while the native window still exists, then platform. */
	if(NULL != run->engine)
		abyssal_engine_destroy(run->engine);
	if(NULL != run->platform)
		abyssal_platform_glfw_shutdown(run->platform);
	if(run->shaders_owned)
		abyssal_platform_glfw_free_shaders(run->shaders, DEMO_SHADER_COUNT);
	if(run->settings_owned)
		abyssal_platform_glfw_free_settings(&run->settings);
	free(run->config);
	free(run->root);
	free(run->engine_argv);
}

// One shader description per SPIR-V file: stage, path, entry point / Une description de shader par fichier SPIR-V : étage, chemin, point d'entrée.
static const abyssal_platform_glfw_shader_file DEMO_SHADER_FILES[DEMO_SHADER_COUNT] =
{
	{ ABYSSAL_SHADER_STAGE_VERTEX, DEMO_VERTEX_SHADER_PATH, "main" },
	{ ABYSSAL_SHADER_STAGE_FRAGMENT, DEMO_FRAGMENT_SHADER_PATH, "main" },
};

// Push constants of the shaders: one VERTEX range {float angle; float aspect;} at offset 0 / Push constants des shaders : une plage VERTEX {float angle; float aspect;} à l'offset 0.
static const abyssal_engine_push_constant_range DEMO_PUSH_RANGES[] =
{
	{ ABYSSAL_SHADER_STAGE_BIT(ABYSSAL_SHADER_STAGE_VERTEX), 0u, 8u },
};

/**
 * @brief   Launcher, settings, shaders, platform and engine, then the frame loop; resources stay in @p run.
 *
 * @par Français
 *          Lanceur, réglages, shaders, plateforme et moteur, puis la boucle ; les ressources restent dans @p run.
 *
 * @return  0 success / quit, 1 runtime failure, 2 command-line error.
 */
static int app_run_start(app_run* run, const char* argv0, const game_options_t* options)
{
	int status = EXIT_SUCCESS;
	char validated[1024];
	snprintf(validated, sizeof(validated), "%s", run->config);

	if(!options->no_launcher)
	{
		AbyssalLauncherResult result = run_launcher(run->root, run->config, validated, sizeof(validated), argv0, options->auto_play_ms);
		if(ABYSSAL_LAUNCHER_QUIT == result)
			return EXIT_SUCCESS;
		if(ABYSSAL_LAUNCHER_PLAY != result)
		{
			status = EXIT_FAILURE;
			return status;
		}
	}

	/* resources_dir and config paths are relative to the app root (old engine chdir'd). */
#ifdef _WIN32
	if(0 != _chdir(run->root))
#else
	if(0 != chdir(run->root))
#endif
	{
		fprintf(stderr, "Error: unable to chdir to the app directory.\n");
		status = EXIT_FAILURE;
		return status;
	}

	if(RETURN_SUCCESS != abyssal_platform_glfw_load_settings(validated, options->engine_argc, run->engine_argv, &run->settings))
	{
		fprintf(stderr, "Error: invalid engine options or config.\n");
		status = EXIT_USAGE;
		return status;
	}
	run->settings_owned = 1;

	abyssal_engine_config_init(&run->ecfg);
	run->ecfg.settings = run->settings;

	// The app owns its shader code; the engine builds (and owns) the pipeline from it
	// L'application possède le code de ses shaders ; le moteur construit le pipeline
	abyssal_engine_status estatus = abyssal_platform_glfw_load_shaders(DEMO_SHADER_FILES, DEMO_SHADER_COUNT, run->shaders);
	if(RETURN_SUCCESS != estatus)
	{
		fprintf(stderr, "Error: unable to load the shaders from %s (%s)\n", DEMO_SHADERS_DIR, abyssal_engine_status_string(estatus));
		status = EXIT_FAILURE;
		return status;
	}
	run->shaders_owned = 1;
	run->ecfg.graphics_pipeline.shaders = run->shaders;
	run->ecfg.graphics_pipeline.shader_count = DEMO_SHADER_COUNT;

	// The graphics pipeline the engine draws (API v8): the shaders above, the layout, defaults for the rest
	// Le pipeline graphique dessiné par le moteur (API v8) : les shaders ci-dessus, le layout, le reste par défaut
	// Layout: no descriptor set, the push constant range above / Layout : aucun descriptor set, la plage de push constants ci-dessus
	run->ecfg.graphics_pipeline.layout.push_constant_ranges = DEMO_PUSH_RANGES;
	run->ecfg.graphics_pipeline.layout.push_constant_range_count = (uint32_t)(sizeof(DEMO_PUSH_RANGES) / sizeof(DEMO_PUSH_RANGES[0]));
	// run->ecfg.graphics_pipeline.vertex_input stays zero (config_init): the vertex shader reads no attribute, gl_VertexIndex only
	// run->ecfg.graphics_pipeline.vertex_input reste à zéro (config_init) : le vertex shader ne lit aucun attribut, gl_VertexIndex seulement
	// run->ecfg.graphics_pipeline.state stays zero (config_init): default states (triangle list, fill, back-face culling, clockwise, no depth, no blending, 1 sample)
	// run->ecfg.graphics_pipeline.state reste à zéro (config_init) : états par défaut (liste de triangles, remplissage, culling arrière, horaire, sans profondeur ni blend, 1 échantillon)
	// run->ecfg.graphics_pipeline.attachments stays zero: one swapchain colour attachment / un attachment couleur swapchain
	// No pipeline created at run time; run->ecfg.allocator stays zero: engine default host allocator
	// Aucun pipeline créé à l'exécution ; run->ecfg.allocator reste à zéro : allocateur hôte par défaut du moteur

	abyssal_platform_glfw_config pcfg;
	abyssal_platform_glfw_config_init(&pcfg);
	pcfg.title = DEMO_TITLE;
	if(options->windowed)
	{
		pcfg.fullscreen = 0;
		pcfg.width = 1280;
		pcfg.height = 720;
		pcfg.resizable = 1;
	}

	printf("Engine: create\n");
	fflush(stdout);

	estatus = abyssal_platform_glfw_init(&pcfg, &run->platform);
	if(RETURN_SUCCESS != estatus)
	{
		fprintf(stderr, "Error: platform init failed (%s)\n", abyssal_engine_status_string(estatus));
		status = EXIT_FAILURE;
		return status;
	}

	abyssal_engine_host host;
	memset(&host, 0, sizeof(host));
	abyssal_platform_glfw_fill_host(run->platform, &host);

	estatus = abyssal_engine_create(&host, &run->ecfg, &run->engine);
	// The engine copied the pipeline description (shaders included) / le moteur a copié la description du pipeline (shaders compris)
	abyssal_platform_glfw_free_shaders(run->shaders, DEMO_SHADER_COUNT);
	run->shaders_owned = 0;
	if(RETURN_SUCCESS != estatus)
	{
		fprintf(stderr, "Error: engine create failed (%s)\n", abyssal_engine_status_string(estatus));
		status = EXIT_FAILURE;
		return status;
	}

	printf("Engine: run\n");
	fflush(stdout);

	abyssal_platform_glfw_run_options run_opts;
	memset(&run_opts, 0, sizeof(run_opts));
	run_opts.max_frames = options->max_frames;
	run_opts.print_summary = options->stats;

	abyssal_platform_glfw_run_summary summary;
	memset(&summary, 0, sizeof(summary));
	// The platform host owns the loop: poll_events -> abyssal_engine_frame
	// once per displayed frame, on this thread; the engine is passive and
	// presents inside the frame (host.present is NULL).
	// L'hôte plateforme possède la boucle : poll_events ->
	// abyssal_engine_frame à chaque image, sur ce thread ; le moteur est
	// passif et présente lui-même dans l'appel (host.present NULL).
	estatus = abyssal_platform_glfw_run(run->platform, run->engine, &run_opts, &summary);
	printf("Engine: stopped (%d %s)\n", (int)estatus, abyssal_engine_status_string(estatus));
	fflush(stdout);
	status = (RETURN_SUCCESS == estatus) ? EXIT_SUCCESS : EXIT_FAILURE;
	return status;
}

/*
 * Execution walkthrough, from main() to exit / Parcours d'exécution, de
 * main() à la sortie :
 *
 *  1. main() parses the command line (parse_args): the application options
 *     (--no-launcher, --max-frames N, --windowed, --stats, --list-gpus,
 *     --help/-h, --config <path>, --launcher-autoplay[=ms]) are consumed
 *     here; every other argument is an engine override forwarded as-is to
 *     abyssal_platform_glfw_load_settings()
 *     (built-in defaults < etc/config.ini < CLI,
 *     abyssal-engine docs/engine-contract.md section 4). Parse errors exit 2;
 *     --help exits 0; --list-gpus lists the GPUs via
 *     abyssal_platform_glfw_print_gpus() and exits.
 *  2. Unless --no-launcher: abyssal_engine_list_gpus() enumerates the Vulkan
 *     GPUs (no window), then abyssal_launcher_run() shows the GTK4 launcher
 *     modally in this process with the demo theme. "Quit" ends the program
 *     (exit 0); "Play" continues. The launcher never starts a separate
 *     engine process.
 *  3. app_run_start() builds the engine configuration: chdir to the app root;
 *     abyssal_platform_glfw_load_settings() resolves the settings (INI +
 *     CLI overrides); abyssal_platform_glfw_load_shaders() reads the app's
 *     SPIR-V shaders from res/shaders (the engine does no file IO);
 *     abyssal_platform_glfw_init() opens the PC runtime (GLFW window +
 *     Vulkan surface host); abyssal_platform_glfw_fill_host() fills the
 *     engine host callbacks (surface creation via glfwCreateWindowSurface;
 *     present/log = NULL: the engine presents inside the frame); then
 *     abyssal_engine_create() copies the settings, the graphics pipeline
 *     description and the shaders into its own memory and allocates its
 *     central state (engine default host allocator because
 *     ecfg.allocator is all zero); Vulkan objects are built at the first
 *     ABYSSAL_EV_SURFACE_CREATED. The app's shader buffers are freed right
 *     after create (deep copy by the engine).
 *  4. abyssal_platform_glfw_run() owns the loop today: it is the platform
 *     host, not the engine and not an engine thread. On the main thread,
 *     until quit / --max-frames / error, it repeats
 *     abyssal_platform_glfw_poll_events() (window close ->
 *     ABYSSAL_EV_QUIT; framebuffer resize -> ABYSSAL_EV_SURFACE_RESIZED,
 *     0x0 when iconified) and abyssal_engine_frame(now_ns, ...) once per
 *     displayed frame. Inside the call: events are applied, the fixed-timestep
 *     simulation steps (0 .. max_steps_per_frame), one render pass is drawn
 *     and presented (host->present is NULL, so the engine presents with
 *     vkQueuePresentKHR). No allocation in steady state.
 *  5. Shutdown: abyssal_engine_destroy() (GPU objects, pipelines, central
 *     state -- called while the native window still exists),
 *     abyssal_platform_glfw_shutdown() (window + glfwTerminate), then
 *     app_run_cleanup() releases the app's remaining resources; main returns
 *     the status (0 success / quit, 1 runtime failure, 2 command-line error).
 *
 * Who owns what: the platform host owns the window, the Vulkan surface, the
 * event loop and the monotonic clock; the engine is passive (called once per
 * frame by the host, same thread); the application controls the command
 * line, the configuration, the shader code, the graphics pipeline
 * description and the windowed/fullscreen choice.
 *
 * Qui possède quoi : l'hôte plateforme possède la fenêtre, la surface
 * Vulkan, la boucle d'événements et l'horloge monotone ; le moteur est
 * passif (appelé une fois par image par l'hôte, même thread) ; l'application
 * contrôle la ligne de commande, la configuration, le code des shaders, la
 * description du pipeline graphique et le choix fenêtré / plein écran.
 */

/**
 * @brief   Startup sequence: launcher, then engine in the same process.
 *
 * @return  0 success / quit, 1 runtime failure, 2 command-line error.
 */
int main(int argc, char** argv)
{
	game_options_t options;
	if(0 != parse_args(argc, argv, &options))
	{
		print_usage(stderr, argv[0]);
		free(options.engine_argv);
		return EXIT_USAGE;
	}
	if(options.help)
	{
		print_usage(stdout, argv[0]);
		free(options.engine_argv);
		return EXIT_SUCCESS;
	}
	if(options.list_gpus)
	{
		free(options.engine_argv);
		return abyssal_platform_glfw_print_gpus(stdout);
	}

	printf("%s (%s) - engine %s, launcher %s\n", DEMO_TITLE, DEMO_VERSION, abyssal_engine_version(), abyssal_launcher_version());

	// --config is relative to the caller's directory: resolve it first
	// --config est relatif au répertoire de l'appelant : à résoudre d'abord
	char* config = NULL;
	char* root = game_root();
	if(NULL == root)
	{
		fprintf(stderr, "Error: unable to locate the app directory.\n");
		free(options.engine_argv);
		return EXIT_FAILURE;
	}
	if(NULL != options.config_path)
		config = absolute_path(options.config_path);
	else
	{
		size_t length = strlen(root) + 1 + strlen(DEMO_CONFIG_PATH) + 1;
		config = (char*)malloc(length);
		if(NULL != config)
			snprintf(config, length, "%s/%s", root, DEMO_CONFIG_PATH);
	}
	if(NULL == config)
	{
		fprintf(stderr, "Error: unable to resolve the config path.\n");
		free(root);
		free(options.engine_argv);
		return EXIT_FAILURE;
	}
	printf("App directory: %s\nConfig: %s\n", root, config);

	app_run run;
	memset(&run, 0, sizeof(run));
	run.root = root;
	run.config = config;
	run.engine_argv = options.engine_argv;

	int status = app_run_start(&run, argv[0], &options);
	app_run_cleanup(&run);
	return status;
}
