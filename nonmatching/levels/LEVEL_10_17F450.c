/* USA LEVEL_10.REL [0x17F450, 0x17F648).
 * Isolated link with gnu-ee-trial-divpad (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 492/504 linked bytes, 116 differing words,
 * first differing word +0x0.
 *
 * Retry: Determine the original mode dispatch and random-value lifetime, then recheck rand, cosf
 * and sqrtf sites.
 */

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    char pad00[0x5C];
    Point *position;
    char pad60[4];
    float opening;
    float angle;
    float scale;
    unsigned int style;
} MachineState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    MachineState *state;
} Machine;

extern unsigned int D_0022B6EC;
extern int rand(void);
extern float cosf(float angle);
extern void func_108F28(float *obj, float value);
extern void func_108F30(char *obj, int color);
extern void func_09D0E0(Point *position, unsigned int style, int color, int slot,
                       float xScale, float yScale, float cosine, float sine);

void func_17F450(Machine *obj)
{
    MachineState *state = obj->state;
    unsigned int color = 0xFF40FF40u;
    unsigned int alpha;
    float opening;
    float angle;
    float scale;
    float cosine;
    float sine;
    Point *position;
    unsigned int style;

    switch (obj->mode) {
    case 2:
        alpha = (unsigned int)(rand() % 255) << 24;
        func_108F30((char *)state, (D_0022B6EC & 0xFFFFFFu) | alpha);
        color = alpha | 0x40FF40u;
        break;
    case 1:
        break;
    default:
        return;
    }

    opening = state->opening + 0.016666668f;
    state->opening = opening;
    if (0.2f < opening)
        state->opening = 0.2f;
    func_108F28((float *)state, state->opening);

    scale = state->scale + 0.016666668f;
    state->scale = scale;
    if (1.0f < scale)
        state->scale = 1.0f;
    angle = state->angle + 0.03490659f;
    state->angle = angle;
    if (3.1415927f < angle)
        state->angle = angle - 6.2831855f;
    angle = state->angle;
    position = state->position;
    style = state->style;
    scale = state->scale;
    cosine = cosf(angle);
    sine = __builtin_sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    func_09D0E0(position, style, color, 0, scale, scale, cosine, sine);
}
