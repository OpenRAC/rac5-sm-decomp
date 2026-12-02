/* USA LEVEL_05 0x17EF38, pinned / gnu-ee-trial, -O2 -G0.
 * 1064/1260 linked bytes, 310 differing words starting at +0x10.
 * Recover the phase-wrap lifetimes and renderer call layout. */

typedef struct {
    float u;
    float v;
} Phase;

typedef struct {
    unsigned char pad_00[0x1C];
    Phase phase;
} State;

typedef struct {
    float row[4][4];
} Transform;

typedef struct {
    Transform transform;
    unsigned char pad_40[0x18];
    State *state;
    unsigned char pad_5C[0x14];
    float angle;
} Object;

typedef struct {
    unsigned char pad_00[0x20];
    float direction[3];
} View;

typedef struct {
    float row[4][3];
} DrawTransform;

typedef struct {
    int count;
    DrawTransform *transform;
    Phase phase;
    Phase parameters;
    unsigned int color;
} DrawParams;

extern const float D_00206D98[];
extern const Phase D_002109E8;
extern const Phase D_002109F0;
extern unsigned int D_001F76FC;
extern unsigned int D_001F76F8;
extern unsigned int D_001E57F4;
extern unsigned char D_00382FA0[];
extern int D_002884E8;
extern int D_002884F0;
extern int D_002884F8;

extern View *func_0011D8(void);
extern int rand(void);
extern void func_099F88(const float *, const float *, unsigned int, unsigned int,
                       float, float, float, float);
extern void func_11F8B8(DrawTransform *, const Transform *);
extern void func_095FD0(void *, int, unsigned int, int, int, DrawParams *, int);

static __inline__ void AdvancePhase(float *phase, float increment, float limit)
{
    float value = *phase + increment;
    *phase = value;
    if (limit < value)
        *phase = value - limit + 0.0f;
}

void func_17EF38(Object *object)
{
    const float *axis = object->transform.row[2];
    const float *origin = object->transform.row[3];
    State *state = object->state;
    float center[3];
    const float *look;
    float facing;
    unsigned int color = 0xFFFFFFFFu;
    DrawTransform transform;
    DrawParams params;
    int i;

    AdvancePhase(&object->angle, 0.100000009f, 6.2831855f);
    AdvancePhase(&state->phase.u, D_002109F0.u, 1.0f);
    AdvancePhase(&state->phase.v, D_002109F0.v, 1.0f);

    center[0] = origin[0] + axis[0] * 1.75f;
    center[1] = origin[1] + axis[1] * 1.75f;
    center[2] = origin[2] + axis[2] * 1.75f;
    if (func_0011D8())
        look = func_0011D8()->direction;
    else
        look = D_00206D98;
    facing = look[0] * axis[0] + look[2] * axis[2];
    if (facing < -0.8f) {
        float ratio = (-facing - 0.8f) / 0.19999999f;
        unsigned int alpha = 255 + (int)(ratio * -255.0f);
        color = (color & 0xFFFFFFu) | alpha << 24;
        for (i = 0; i < 20; i++) {
            float angle_a = (float)rand() * 4.656612873e-10f * 6.2831855f - 3.1415927f;
            float angle_b = (float)rand() * 4.656612873e-10f * 6.2831855f - 3.1415927f;
            func_099F88(center, axis, D_001F76FC, 0xFF2222FFu,
                        ratio * 0.1f, ratio * 1.5f, angle_a, angle_b);
        }
    }

    func_11F8B8(&transform, &object->transform);
    for (i = 0; i < 3; i++) {
        transform.row[1][i] *= 3.3f;
        transform.row[2][i] *= 5.0f;
        transform.row[3][i] = (origin[i] + axis[i] * 1.5f) + axis[i] * 5.0f;
    }
    params.count = 15;
    params.transform = &transform;
    params.phase = state->phase;
    params.parameters = D_002109E8;
    params.color = color;
    if (D_001E57F4 & 1) {
        D_002884E8 = 0;
        D_002884F0 = 0;
        D_002884F8 = -1;
        func_095FD0(D_00382FA0, 0x22, D_001F76F8, 0, 0, &params, 0);
    }
}
