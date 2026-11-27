# Graphe des dépendances internes — `apps/00_Abyssal_Engine_Demo`

Ce document présente les dépendances entre les modules **de cette application uniquement**.

## Modules

| Répertoire | Fichiers principaux | Rôle | Dépendances internes | Dépendances externes |
|---|---|---|---|---|
| `src/` | sources de la démo | Implémentation du jeu | `engine/` (via `libabyssal_engine`) | none |
| `res/shaders/` | `*.spv` | Shaders SPIR-V (générés au build) | none | glslangValidator (build) |

Le graphe visuel produit par `graphify` se trouve sous `graphify-out/graph.html` (voir `graphify-out/GRAPH_REPORT.md`).
