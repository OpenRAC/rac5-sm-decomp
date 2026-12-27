/* RAC5 role
 * Symbol: func_1357A0
 * Name: InitMotionTuning
 * Kind: inferred
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Resets the shared vector and initializes nine motion parameters for a
 *   nonnull object and ID 0xFFFF. Scales acceleration by the square of 30/25 and
 *   damping by raising 0.97 to that ratio.
 * Evidence: func_1358F8 supplies the sentinel. The different time factors in D_002D3ED8
 *   suggest motion, but the field names are unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x136A38
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Tune150FB0 {
    float f[11];
};

extern float D_002D3EC8[4];
extern struct Tune150FB0 D_002D3ED8;

extern float powf(float x, float y);
extern void *memset(void *dst, int c, unsigned int n);

void func_1357A0(void *obj, int id)
{
    struct Tune150FB0 t;
    struct Tune150FB0 *dst;

    if (id == 0xFFFF && obj != 0) {
        dst = &D_002D3ED8;
        D_002D3EC8[0] = 0.0f;
        D_002D3EC8[1] = 0.0f;
        D_002D3EC8[2] = 0.0f;
        D_002D3EC8[3] = 1.0f;
        memset(&t, 0, sizeof(t));
        t.f[0] = 0.012f;
        t.f[1] = (0.20000002f * STEP);
        t.f[2] = 0.1f;
        t.f[3] = 0.3f;
        t.f[4] = (0.005f * STEP * STEP);
        t.f[5] = powf(0.97f, STEP);
        t.f[6] = 25.000498f;
        t.f[7] = (45.000896f / STEP);
        t.f[8] = (6.000119f / STEP);
        *dst = t;
    }
}
