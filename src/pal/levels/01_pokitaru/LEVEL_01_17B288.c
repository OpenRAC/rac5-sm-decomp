/* RAC5 role
 * Symbol: func_17B288
 * Name: UpdateHeadShrapnel
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Updates a tumbling fragment and emits particles along its motion in mode
 *   zero, with a one in five chance of a reverse burst. Other modes can emit a random
 *   nearby particle after the lifetime threshold.
 * Evidence: The HeadShrapnel callback stops if func_1CFF28 fails. func_0E0030 takes the
 *   normalized velocity and func_0DC828 uses a separate one in 100 test.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x17C5F0
 */
#define PARTICLE_OPTIONS D_002220F8
#define PARTICLE_EMITTER D_00222138
#define PARTICLE_BURST D_00395F30
#define UPDATE_PARTICLE_STATE func_1CFF28
#define ACCUMULATE_PARTICLE_BURST func_0E0030
#define EMIT_BURST func_0DC998
#define EMIT_RADIUS_SAMPLE func_0DC828
#include "guarded_particle_update_layout.h" /* sha256: 591580fb6ae1aa2748aa2fead82232b97e0825024d124d82e00eb50b3e7f0054 */

void func_17B288(ShrapnelObject *object, float frameDelta)
{
    ShrapnelState *state = object->state;
    Vec3 sample;

    (void)frameDelta;
    if (!UPDATE_PARTICLE_STATE(object, state, PARTICLE_OPTIONS, 1.0f))
        return;
    if (object->mode == 0) {
        if (normalize(&sample, &state->velocity)) {
            ACCUMULATE_PARTICLE_BURST(&object->position, &sample, &PARTICLE_BURST, &state->accumulator);
            if ((float)rand() * (1.0f / 2147483648.0f) <= 0.19999999f) {
                sample.x = -sample.x;
                sample.y = -sample.y;
                sample.z = -sample.z;
                EMIT_BURST(&object->position, &sample, &PARTICLE_EMITTER, 0);
            }
        }
    } else if (PARTICLE_OPTIONS[1] <= object->lifetime) {
        const float randScale = 1.0f / 2147483648.0f;

        if ((float)rand() * randScale <= (1.0f / 100.0f)) {
            float angle;
            float cosine;
            float sine;
            float xy;
            float distance;

            sample.z = (float)rand() * (2.0f * randScale) - 1.0f;
            angle = (float)rand() * (6.2831855f * randScale) - 3.1415927f;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            xy = sqrtf(1.0f - sample.z * sample.z);
            sample.x = cosine * xy;
            sample.y = sine * xy;
            distance = PARTICLE_OPTIONS[0];
            distance *= (float)rand() * randScale;
            offset_sample(&sample, &object->position, distance);
            EMIT_RADIUS_SAMPLE(&sample, &PARTICLE_EMITTER, 0);
        }
    }
}
