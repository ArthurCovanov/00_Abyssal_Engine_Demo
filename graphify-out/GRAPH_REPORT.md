# Graph Report - 00_Abyssal_Engine_Demo  (2026-11-29)

## Corpus Check
- 10 files · ~6,608 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 29 file(s) not represented in the graph (top: (none) 15, .po 5, .css 3)
- WARNING: 29 of 40 files seen (72%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 89 nodes · 114 edges · 8 communities (6 shown, 2 thin omitted)
- Extraction: 95% EXTRACTED · 5% INFERRED · 0% AMBIGUOUS · INFERRED: 6 edges (avg confidence: 0.93)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `8ca71eab`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- apps-00.md
- main.c
- 00 - Abyssal Engine Demo
- triangle_scene.c
- Fonctionnement — `apps/00_Abyssal_Engine_Demo`
- build_win.sh
- launch.sh

## God Nodes (most connected - your core abstractions)
1. `00 - Abyssal Engine Demo` - 10 edges
2. `main()` - 8 edges
3. `app_run_start()` - 7 edges
4. `How it runs` - 6 edges
5. `Vault Obsidian — `apps/00_Abyssal_Engine_Demo`` - 6 edges
6. `Fonctionnement — `apps/00_Abyssal_Engine_Demo`` - 6 edges
7. `on_press()` - 5 edges
8. `triangle_scene_app()` - 5 edges
9. `Architecture — `apps/00_Abyssal_Engine_Demo`` - 5 edges
10. `parse_args()` - 4 edges

## Surprising Connections (you probably didn't know these)
- `How it runs` --references--> `scene_render()`  [INFERRED]
  README.md → src/triangle_scene.c
- `How it runs` --references--> `parse_args()`  [INFERRED]
  README.md → src/main.c
- `How it runs` --references--> `app_run_cleanup()`  [INFERRED]
  README.md → src/main.c
- `How it runs` --references--> `app_run_start()`  [INFERRED]
  README.md → src/main.c
- `How it runs` --references--> `main()`  [INFERRED]
  README.md → src/main.c

## Import Cycles
- None detected.

## Communities (8 total, 2 thin omitted)

### Community 0 - "apps-00.md"
Cohesion: 0.12
Nodes (16): Architecture, Architecture — `apps/00_Abyssal_Engine_Demo`, Build, Dépendances (bibliothèques liées, non graphées en interne), Fonctionnement, Graph de dépendances internes, IDEA — `apps/00_Abyssal_Engine_Demo`, Liens vers le workspace (+8 more)

### Community 1 - "main.c"
Cohesion: 0.15
Nodes (9): How it runs, absolute_path(), app_run_cleanup(), app_run_start(), game_root(), main(), parse_args(), print_usage() (+1 more)

### Community 2 - "00 - Abyssal Engine Demo"
Cohesion: 0.12
Nodes (15): Graphe des dépendances internes — `apps/00_Abyssal_Engine_Demo`, Modules, Documentation technique, Graphe de dépendances internes, Index du coffre Obsidian — `apps/00_Abyssal_Engine_Demo`, Notes, 00 - Abyssal Engine Demo, Build (Windows, MSYS2 UCRT64, from git-bash) (+7 more)

### Community 3 - "triangle_scene.c"
Cohesion: 0.18
Nodes (8): default_speed(), on_press(), scene_init(), scene_render(), scene_shutdown(), scene_update(), triangle_scene_app(), triangle_scene_hash()

### Community 4 - "Fonctionnement — `apps/00_Abyssal_Engine_Demo`"
Cohesion: 0.33
Nodes (6): Codes de sortie, Constantes du jeu (`src/main.h`), Fonctionnement — `apps/00_Abyssal_Engine_Demo`, IDEA, Possession des shaders, Séquence de démarrage

### Community 8 - "build_win.sh"
Cohesion: 0.50
Nodes (3): MSYSTEM, PATH, build_win.sh script

## Knowledge Gaps
- **3 isolated node(s):** `MSYSTEM`, `PATH`, `PATH`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 47 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **2 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `00 - Abyssal Engine Demo` connect `00 - Abyssal Engine Demo` to `main.c`?**
  _High betweenness centrality (0.492) - this node is a cross-community bridge._
- **Are the 2 inferred relationships involving `app_run_start()` (e.g. with `How it runs` and `triangle_scene_app()`) actually correct?**
  _`app_run_start()` has 2 INFERRED edges - model-reasoned connections that need verification._
- **What connects `MSYSTEM`, `PATH`, `PATH` to the rest of the system?**
  _3 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `apps-00.md` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._
- **Why does `How it runs` connect `main.c` to `00 - Abyssal Engine Demo`, `triangle_scene.c`?**
  _High betweenness centrality (0.432) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `How it runs` (e.g. with `app_run_cleanup()` and `app_run_start()`) actually correct?**
  _`How it runs` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Should `main.c` be split into smaller, more focused modules?**
  _Cohesion score 0.1471861471861472 - nodes in this community are weakly interconnected._