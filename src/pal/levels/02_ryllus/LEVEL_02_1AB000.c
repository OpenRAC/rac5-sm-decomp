/* RAC5 role
 * Symbol: func_1AB000
 * Name: InitBurstParameters
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Clears the shared direction and sets its fourth component to one.
 *   Initializes seven particle parameters starting with 0.048 when given a nonnull
 *   object and ID 0xFFFF.
 * Evidence: func_1AC030 supplies the sentinel. func_1A9E58 passes D_003AED90 to
 *   func_1E8E90 for a colored burst. The individual parameter names are unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1AC4C8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Tune195950 {
    float f[7];
};

extern float D_003AED80[4];
extern struct Tune195950 D_003AED90;

extern float powf(float x, float y);
extern void *memset(void *dst, int c, unsigned int n);

void func_1AB000(void *obj, int id)
{
    struct Tune195950 t;
    struct Tune195950 *dst;

    if (id == 0xFFFF && obj != 0) {
        dst = &D_003AED90;
        D_003AED80[0] = 0.0f;
        D_003AED80[1] = 0.0f;
        D_003AED80[2] = 0.0f;
        D_003AED80[3] = 1.0f;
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
