#version 450
#extension GL_ARB_separate_shader_objects : enable

/*
 * @file    base.frag
 * @brief   Fragment shader of the demo: emit the interpolated vertex colour
 *          with alpha 1.0 (GLSL 450).
 *
 * @details Runs once per fragment: reads fragColor (location 0, interpolated
 *          from the vertex shader) and writes outColor (location 0) =
 *          vec4(fragColor, 1.0) into the single swapchain colour attachment
 *          of the pipeline (default state: no blending, all colour channels
 *          written). This is the colour output at location 0 expected by the
 *          "v0 SHADER INTERFACE CONTRACT" of <abyssal_engine/engine.h>.
 *          Compiled at build time to res/shaders/base.frag.spv by
 *          bld/Makefile_shaders; read and copied by the engine at create
 *          (the engine deep-copies the SPIR-V: the app buffers are freed
 *          right after abyssal_engine_create).
 *
 * @par Français
 *          Shader de fragment de la démo : restitue la couleur du vertex
 *          interpolée avec alpha 1.0. Lit fragColor (emplacement 0, interpolé
 *          depuis le vertex shader) et écrit outColor (emplacement 0) =
 *          (fragColor, 1.0) dans l'unique attachement couleur de la chaîne
 *          d'échange du pipeline (état par défaut : pas de blend, tous les
 *          canaux écrits) — la sortie couleur à l'emplacement 0 attendue par
 *          le contrat d'interface "v0" de <abyssal_engine/engine.h>. Compilé
 *          à la construction en res/shaders/base.frag.spv
 *          (bld/Makefile_shaders) ; lu et copié par le moteur à la création
 *          (copie profonde des mots SPIR-V : les tampons de l'application
 *          sont libérés juste après abyssal_engine_create).
 */
layout(location = 0) in vec3 fragColor;

layout(location = 0) out vec4 outColor;

void main() {
    outColor = vec4(fragColor, 1.0);
}