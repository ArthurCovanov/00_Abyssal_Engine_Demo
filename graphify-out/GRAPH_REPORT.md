# Graph Report - 00_Abyssal_Engine_Demo  (2026-12-03)

## Corpus Check
- 14 files · ~8,426 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 26 file(s) not represented in the graph (top: (none) 15, .po 5, .ini 1)
- WARNING: 26 of 42 files seen (62%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 97 nodes · 133 edges · 12 communities (9 shown, 3 thin omitted)
- Extraction: 95% EXTRACTED · 5% INFERRED · 0% AMBIGUOUS · INFERRED: 6 edges (avg confidence: 0.93)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `750f2b0c`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- apps-00.md
- index.md
- triangle_scene.c
- 00 - Abyssal Engine Demo
- msys2_env.sh
- Vault Obsidian — `apps/00_Abyssal_Engine_Demo`
- How it runs
- build_win.sh
- launch.sh
- app_run_start
- main

## God Nodes (most connected - your core abstractions)
1. `00 - Abyssal Engine Demo` - 10 edges
2. `main()` - 8 edges
3. `app_run_start()` - 7 edges
4. `How it runs` - 6 edges
5. `Vault Obsidian — `apps/00_Abyssal_Engine_Demo`` - 6 edges
6. `Fonctionnement — `apps/00_Abyssal_Engine_Demo`` - 6 edges
7. `msys2__find_root()` - 5 edges
8. `on_press()` - 5 edges
9. `scene_update()` - 5 edges
10. `triangle_scene_app()` - 5 edges

## Surprising Connections (you probably didn't know these)
- `How it runs` --references--> `parse_args()`  [INFERRED]
  README.md → src/main.c
- `How it runs` --references--> `app_run_start()`  [INFERRED]
  README.md → src/main.c
- `How it runs` --references--> `main()`  [INFERRED]
  README.md → src/main.c
- `How it runs` --references--> `app_run_cleanup()`  [INFERRED]
  README.md → src/main.c
- `How it runs` --references--> `scene_render()`  [INFERRED]
  README.md → src/triangle_scene.c

## Import Cycles
- None detected.

## Communities (12 total, 3 thin omitted)

### Community 0 - "apps-00.md"
Cohesion: 0.12
Nodes (16): Architecture — `apps/00_Abyssal_Engine_Demo`, Build, Codes de sortie, Constantes du jeu (`src/main.h`), Dépendances (bibliothèques liées, non graphées en interne), Fonctionnement, Fonctionnement — `apps/00_Abyssal_Engine_Demo`, IDEA (+8 more)

### Community 2 - "index.md"
Cohesion: 0.25
Nodes (6): Graphe des dépendances internes — `apps/00_Abyssal_Engine_Demo`, Modules, Documentation technique, Graphe de dépendances internes, Index du coffre Obsidian — `apps/00_Abyssal_Engine_Demo`, Notes

### Community 3 - "triangle_scene.c"
Cohesion: 0.21
Nodes (8): default_speed(), on_press(), scene_init(), scene_shutdown(), scene_update(), start_sound(), triangle_scene_app(), triangle_scene_hash()

### Community 4 - "00 - Abyssal Engine Demo"
Cohesion: 0.22
Nodes (9): 00 - Abyssal Engine Demo, Build (Windows, MSYS2 UCRT64, from git-bash), Command line, Graphe des dépendances internes, Identity rename map (from 01), Layout, Run, Shaders (+1 more)

### Community 5 - "msys2_env.sh"
Cohesion: 0.50
Nodes (7): msys2_enter(), msys2__find_root(), msys2__genuine(), msys2__is_root(), msys2__posix(), msys2__walk_up(), msys2_env.sh script

### Community 6 - "Vault Obsidian — `apps/00_Abyssal_Engine_Demo`"
Cohesion: 0.33
Nodes (6): Architecture, Graph de dépendances internes, Liens vers le workspace, Notes du vault, Vault Obsidian — `apps/00_Abyssal_Engine_Demo`, À propos de ce dossier

### Community 7 - "How it runs"
Cohesion: 0.40
Nodes (3): How it runs, app_run_cleanup(), scene_render()

### Community 10 - "app_run_start"
Cohesion: 0.40
Nodes (3): app_run_start(), parse_args(), run_launcher()

### Community 11 - "main"
Cohesion: 0.40
Nodes (4): absolute_path(), game_root(), main(), print_usage()

## Knowledge Gaps
- **1 isolated node(s):** `PATH`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 45 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **3 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `00 - Abyssal Engine Demo` connect `00 - Abyssal Engine Demo` to `index.md`, `How it runs`?**
  _High betweenness centrality (0.431) - this node is a cross-community bridge._
- **Are the 2 inferred relationships involving `app_run_start()` (e.g. with `How it runs` and `triangle_scene_app()`) actually correct?**
  _`app_run_start()` has 2 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH` to the rest of the system?**
  _1 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `apps-00.md` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `How it runs` connect `How it runs` to `app_run_start`, `main`, `00 - Abyssal Engine Demo`?**
  _High betweenness centrality (0.381) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `How it runs` (e.g. with `app_run_cleanup()` and `app_run_start()`) actually correct?**
  _`How it runs` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Why does `scene_render()` connect `How it runs` to `triangle_scene.c`?**
  _High betweenness centrality (0.129) - this node is a cross-community bridge._