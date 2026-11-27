#version 450
#extension GL_ARB_separate_shader_objects : enable

/*
 * @file    triangle.vert
 * @brief   Vertex shader of the demo: rotate the RGB triangle (GLSL 450,
 *          separate shader objects; no vertex buffer).
 *
 * @details Runs once per vertex: the engine draws 3 vertices per frame with
 *          empty vertex input, so the positions come from gl_VertexIndex
 *          only (default pipeline of the "v0 SHADER INTERFACE CONTRACT" of
 *          <abyssal_engine/engine.h>). Reads the push constants
 *          {float angle; float aspect;}: the engine pushes them before the
 *          draw because the pipeline layout describes a VERTEX range covering
 *          bytes [0, 8) (DEMO_PUSH_RANGES in src/main.c). Rotates the vertex
 *          about the origin, then divides X by aspect so the triangle keeps
 *          its shape at any window size (aspect defaults to 1 when 0).
 *          Writes fragColor (location 0), read by base.frag, which emits one
 *          colour output at location 0 into the single swapchain colour
 *          attachment.
 *          The vertices are recentred on the triangle centroid so rotation
 *          spins the triangle about its own centre.
 *          Compiled at build time to res/shaders/triangle.vert.spv by
 *          bld/Makefile_shaders (glslangValidator -V); read by
 *          abyssal_platform_glfw_load_shaders and copied by
 *          abyssal_engine_create (the engine deep-copies the SPIR-V words:
 *          the app buffers are freed right after create).
 *
 * @par Français
 *          Shader de sommet de la démo : fait tourner le triangle RGB.
 *          S'exécute une fois par sommet (3 sommets par image, pas de tampon
 *          de sommets : les positions viennent de gl_VertexIndex, pipeline
 *          par défaut du contrat d'interface "v0" de
 *          <abyssal_engine/engine.h>). Lit les push constants
 *          {float angle; float aspect;} que le moteur pousse avant le dessin
 *          (plage VERTEX sur les octets [0, 8), DEMO_PUSH_RANGES dans
 *          src/main.c), tourne le sommet autour de l'origine et divise X par
 *          aspect pour que le triangle garde sa forme quelle que soit la
 *          taille de la fenêtre (aspect vaut 1 s'il est 0). Écrit fragColor
 *          (emplacement 0), lu par base.frag, qui émet une seule sortie
 *          couleur à l'emplacement 0 dans l'unique attachement couleur de la
 *          chaîne d'échange. Les sommets sont recentrés sur le centroïde du
 *          triangle pour que la rotation le fasse pivoter autour de son
 *          propre centre. Compilé à la construction en
 *          res/shaders/triangle.vert.spv (bld/Makefile_shaders,
 *          glslangValidator -V) ; lu par abyssal_platform_glfw_load_shaders
 *          et copié par abyssal_engine_create (copie profonde des mots
 *          SPIR-V : les tampons de l'application sont libérés juste après la
 *          création).
 */
layout(push_constant) uniform PushConstants {
    float angle;
    float aspect;
} pc;

layout(location = 0) out vec3 fragColor;

// Vertices recentred on the triangle centroid so rotation (about the origin)
// spins the triangle about its own centre. Original points were
// (0,-0.5), (0.5,0.5), (-0.5,0.5) with centroid (0, +1/6); subtract that.
vec2 positions[3] = vec2[](
    vec2( 0.0, -2.0/3.0),  // was (0, -0.5)  - (0, 1/6)
    vec2( 0.5,  1.0/3.0),  // was (0.5, 0.5) - (0, 1/6)
    vec2(-0.5,  1.0/3.0)   // was (-0.5, 0.5)- (0, 1/6)
);

vec3 colors[3] = vec3[](
    vec3(1.0, 0.0, 0.0),
    vec3(0.0, 1.0, 0.0),
    vec3(0.0, 0.0, 1.0)
);

void main() {
    vec2 p = positions[gl_VertexIndex];
    float c = cos(pc.angle);
    float s = sin(pc.angle);
    vec2 rotated = vec2(c * p.x - s * p.y, s * p.x + c * p.y);
    float aspect = (pc.aspect > 0.0) ? pc.aspect : 1.0;
    rotated.x = rotated.x / aspect;
    gl_Position = vec4(rotated, 0.0, 1.0);
    fragColor = colors[gl_VertexIndex];
}
