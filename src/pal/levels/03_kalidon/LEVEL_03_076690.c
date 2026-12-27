/* RAC5 role
 * Symbol: func_076690
 * Name: UpdateTimedParticles
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: Advances elapsed time, emits at the interval and visits each
 *   linked particle.
 * Evidence: The timer resets before emission. A settings flag enables
 *   the second emitter. The effect is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x076840
 */
#define func_077EA8 func_077C98
#define func_077F58 func_077D48
#define func_075AC0 func_0758B0
#include "timed_particle_update_layout.h" /* sha256: a8e153ff937d3345ba57ec783fa9116266a8432fc083623a25263963ee69aa4b */

void func_076690(Root *root)
{
    Settings *settings = root->settings;
    Root *particle;

    root->elapsed += (1.0f / 25.0f);
    if (root->elapsed >= settings->interval) {
        root->elapsed = 0.0f;
        func_077C98(root);
        if (settings->emit_extra)
            func_077D48(&root->extra_emitter);
    }

    particle = root->next;
    if (particle != root) {
        do {
            func_0758B0(particle, root);
            particle = particle->next;
        } while (particle != root);
    }
}
