/* RAC5 role
 * Symbol: func_05D8E8
 * Name: StartRailHazardReaction
 * Kind: descriptive
 * Subsystem: Player / Grind rails
 * Confidence: high
 * Behavior: Enter rail state 8 with zero speed and a 2/25 s interval. Clear motion and
 *   update the segment and distance if a nearby path point is found.
 * Evidence: SweepActorTouches sets the hazard delay before calling this.
 *   FindClosestPathPoint returns the segment and func_05BFF0 supplies its starting
 *   distance.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x05DA70
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int func_015B60(void *scratch, void *object, void *geometry,
                       int *index, float *value,
                       const float *normal, const float *distance_sq);
extern float func_05BFF0(void *object, int count, float sum);
typedef struct {
    char pad_000[0x30];
    char geom[0xC58];
    int idx_C88;
    float val_C8C;
    float f_C90;
    float f_C94;
    int z_C98;
    int z_C9C;
    int z_CA0;
    char pad_CA4[0x14];
    float c_CB8;
    float c_CBC;
    char pad_CC0[4];
    int e_CC4;
    char pad_CC8[0xC];
    int z_CD4;
} State;
void func_05D8E8(State *state, void *object)
{
    char scratch[16];
    int index;
    float value;
    float result;
    int *zp = &state->z_C98;
    state->e_CC4 = 8;
    state->c_CB8 = (2.0f / 25.0f);
    state->c_CBC = (0.005555556f * STEP * STEP);
    state->z_CD4 = 0;
    state->z_C98 = 0;
    zp[1] = 0;
    zp[2] = 0;
    value = state->val_C8C;
    index = state->idx_C88;
    if (func_015B60(scratch, object, state->geom, &index, &value, 0, 0)) {
        result = func_05BFF0(object, index, 0.0f);
        state->val_C8C = value;
        state->idx_C88 = index;
        state->f_C90 = result;
        state->f_C94 = result + value;
    }
}
