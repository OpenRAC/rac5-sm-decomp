/* RAC5 role
 * Symbol: func_0768A0
 * Name: UpdateTimedEmitter
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Advance elapsed time by 1/25 s. At the configured interval reset the clock,
 *   emit and optionally run the extra emitter. Update each particle in the circular list
 *   every call.
 * Evidence: func_075998 invokes this update. The emit_extra flag gates func_077F58 and
 *   traversal calls func_075AC0 until it reaches the list head.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x076A50
 */
#include "timed_particle_update_layout.h" /* sha256: a8e153ff937d3345ba57ec783fa9116266a8432fc083623a25263963ee69aa4b */

void func_0768A0(Root *root)
{
    Settings *settings = root->settings;
    Root *particle;

    root->elapsed += (1.0f / 25.0f);
    if (root->elapsed >= settings->interval) {
        root->elapsed = 0.0f;
        func_077EA8(root);
        if (settings->emit_extra)
            func_077F58(&root->extra_emitter);
    }

    particle = root->next;
    if (particle != root) {
        do {
            func_075AC0(particle, root);
            particle = particle->next;
        } while (particle != root);
    }
}
