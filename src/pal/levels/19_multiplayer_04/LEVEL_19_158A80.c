/* RAC5 role
 * Symbol: func_158A80
 * Name: InitBurstParameters
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Clears the shared direction and sets its fourth component to one.
 *   Initializes seven particle parameters starting with 0.048 when given a nonnull
 *   object and ID 0xFFFF.
 * Evidence: func_1614C8 supplies the sentinel. func_1578D0 passes D_002E5728 to
 *   func_186668 for a colored burst. The individual parameter names are unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x159DE8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Tune195950 {
    float f[7];
};

extern float D_002E5718[4];
extern struct Tune195950 D_002E5728;

extern float powf(float x, float y);
extern void *memset(void *dst, int c, unsigned int n);

void func_158A80(void *obj, int id)
{
    struct Tune195950 t;
    struct Tune195950 *dst;

    if (id == 0xFFFF && obj != 0) {
        dst = &D_002E5728;
        D_002E5718[0] = 0.0f;
        D_002E5718[1] = 0.0f;
        D_002E5718[2] = 0.0f;
        D_002E5718[3] = 1.0f;
        memset(&t, 0, sizeof(t));
        t.f[0] = 0.048f;
        t.f[1] = powf(0.0f, STEP);
        t.f[2] = 0.55f;
        t.f[3] = 0.05f;
        t.f[4] = 0.02f;
        t.f[5] = 0.15f;
        t.f[6] = 0.5f;
        *dst = t;
    }
}
