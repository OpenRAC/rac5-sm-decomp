/* RAC5 role
 * Symbol: func_18C330
 * Name: InitBurstParameters
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Clears the shared direction and sets its fourth component to one.
 *   Initializes seven particle parameters starting with 0.048 when given a nonnull
 *   object and ID 0xFFFF.
 * Evidence: func_18C588 supplies the sentinel. func_18B188 passes D_00383AA8 to
 *   func_1C1A40 for a colored burst. The individual parameter names are unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x18D820
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Tune195950 {
    float f[7];
};

extern float D_00383A98[4];
extern struct Tune195950 D_00383AA8;

extern float powf(float x, float y);
extern void *memset(void *dst, int c, unsigned int n);

void func_18C330(void *obj, int id)
{
    struct Tune195950 t;
    struct Tune195950 *dst;

    if (id == 0xFFFF && obj != 0) {
        dst = &D_00383AA8;
        D_00383A98[0] = 0.0f;
        D_00383A98[1] = 0.0f;
        D_00383A98[2] = 0.0f;
        D_00383A98[3] = 1.0f;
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
