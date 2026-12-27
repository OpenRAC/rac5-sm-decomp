/* RAC5 role
 * Symbol: func_07D188
 * Name: UpdateTimedParticles
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: Advances elapsed time, emits at the interval and visits each
 *   linked particle.
 * Evidence: The timer resets before emission. A settings flag enables
 *   the second emitter. The effect is unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x07D338
 */
#define func_077EA8 func_07E790
#define func_077F58 func_07E840
#define func_075AC0 func_07C3A8
#include "timed_particle_update_layout.h" /* sha256: a8e153ff937d3345ba57ec783fa9116266a8432fc083623a25263963ee69aa4b */

void func_07D188(Root *root)
{
    Settings *settings = root->settings;
    Root *particle;

    root->elapsed += (1.0f / 25.0f);
    if (root->elapsed >= settings->interval) {
        root->elapsed = 0.0f;
        func_07E790(root);
        if (settings->emit_extra)
            func_07E840(&root->extra_emitter);
    }

    particle = root->next;
    if (particle != root) {
        do {
            func_07C3A8(particle, root);
            particle = particle->next;
        } while (particle != root);
    }
}
