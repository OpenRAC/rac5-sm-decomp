/* RAC5 role
 * Symbol: func_1A0468
 * Name: SpawnShockSoldierSparks
 * Kind: descriptive
 * Subsystem: Enemies / Shock Soldier
 * Confidence: high
 * Behavior: Consumes a pending Shock Soldier request and optionally starts sparks at a
 *   sampled point. In state 15 during animation three, emits two particles between
 *   progress 0.7667 and 0.8333.
 * Evidence: SpawnFollowingSparks uses the sampled position. EmitParticlesFromSphere uses
 *   a point 0.4 units along the first axis of matrix 16 and fixes both sizes at 0.1.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1A1910
 */
#include "clank_spawn_window_update_layout.h" /* sha256: 8ccfb35686c9841572e2f7c6c900c944d2fc664dddf30896153771f36e0fab8c */

void func_1A0468(ClankEffectActor *actor)
{
    ClankEffectState *effect = actor->effect;
    float matrix[16];
    ClankEffectSpawn spawn;
    float progress;

    if (effect->pending == 0)
        return;

    if (effect->sample_position != 0) {
        func_079B18(actor, effect->effect_position, 2);
        effect->position_sampled = 1;
        func_1B6208(actor, effect->effect_position);
    }

    if (actor->state == 15 && func_0798C0((char *)actor) == 3) {
        progress = func_079528(actor);
        if (0.76666665f <= progress && progress <= 0.83333331f) {
            float x, y, z;
            func_079A38(actor, matrix, 16);
            x = matrix[12] + matrix[0] * 0.4f;
            y = matrix[13] + matrix[1] * 0.4f;
            z = matrix[14] + matrix[2] * 0.4f;
            spawn.preset = D_0020F720;
            spawn.position[0] = x;
            spawn.position[1] = y;
            spawn.position[2] = z;
            spawn.minimum_size = spawn.maximum_size = 0.1f;
            func_0F8A40(D_001F2A04, &spawn, 2, 0.0f, 0.0f);
        }
    }

    effect->pending = 0;
}
