typedef struct {
    float elapsed;
    float visibility;
    float scale;
    signed char phase;
    unsigned char pad_0D[3];
} Transition;

extern Transition D_00327C60[];
extern int D_001FC2D0[];
extern float D_001FC2E0[];
extern unsigned char D_001FC2F8[];
extern unsigned char D_001FC300[];

extern void func_01B770(void);
extern int func_0B6020(int index);

static inline float smooth_step(float t)
{
    float squared = t * t;
    return (squared * -2.0f) * t + squared * 3.0f;
}

void func_0B3D78(int index)
{
    Transition *transition = &D_00327C60[index];
    float time;

    switch (transition->phase) {
    case 0:
        func_01B770();
        transition->elapsed += 0.16666667f;
        if (transition->elapsed > 1.0f)
            transition->elapsed = 1.0f;
        time = transition->elapsed;
        if (time <= 0.0001f)
            transition->visibility = 0.0f;
        else if (0.999f <= time)
            transition->visibility = 1.0f;
        else
            transition->visibility = smooth_step(time) + 0.0f;
        if (__builtin_fabsf(transition->elapsed - 1.0f) <= 0.00001f) {
            transition->phase = 1;
            transition->elapsed = 0.0f;
        }
        break;
    case 1:
        transition->elapsed += 0.22222222f;
        if (transition->elapsed > 1.0f)
            transition->elapsed = 1.0f;
        time = transition->elapsed;
        if (time <= 0.0001f)
            transition->scale = 0.1f;
        else if (0.999f <= time)
            transition->scale = 1.0f;
        else
            transition->scale = smooth_step(time) * 0.9f + 0.1f;
        if (__builtin_fabsf(transition->elapsed - 1.0f) <= 0.00001f)
            transition->phase = 2;
        break;
    case 2:
        if (--D_001FC2D0[index] == 0) {
            transition->phase = 3;
            transition->elapsed = 0.0f;
            if (D_001FC300[index] != 0) {
                D_001FC300[index] = 0;
                D_001FC2F8[index] = 1;
                func_0B6020(2);
            }
        }
        break;
    case 3:
        transition->elapsed += 0.22222222f;
        if (transition->elapsed > 1.0f)
            transition->elapsed = 1.0f;
        time = transition->elapsed;
        if (time <= 0.0001f)
            transition->scale = 1.0f;
        else if (0.999f <= time)
            transition->scale = 0.1f;
        else
            transition->scale = smooth_step(time) * -0.9f + 1.0f;
        if (__builtin_fabsf(transition->elapsed - 1.0f) <= 0.00001f) {
            transition->phase = 4;
            transition->elapsed = 1.0f;
        }
        break;
    case 4:
        transition->elapsed -= 0.16666667f;
        if (transition->elapsed < 0.0f)
            transition->elapsed = 0.0f;
        time = transition->elapsed;
        if (time <= 0.0001f)
            transition->visibility = 0.0f;
        else if (0.999f <= time)
            transition->visibility = 1.0f;
        else
            transition->visibility = smooth_step(time) + 0.0f;
        if (__builtin_fabsf(transition->elapsed - 0.0f) <= 0.00001f)
            transition->phase = -1;
        break;
    default:
        D_001FC2E0[index] = 1.0f;
        break;
    }
}

/*
 * USA LEVEL_01.REL 0x0B3D78 to 0x0B4330 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1192 of 1464 code bytes, 364 differing words, first at +0x0.
 * Packed switch table has 5 differing words, first at +0x0.
 * Verify effective 01B770 argument ownership and per-placement data/callee bindings, then inspect the inlined range predicates.
 */
