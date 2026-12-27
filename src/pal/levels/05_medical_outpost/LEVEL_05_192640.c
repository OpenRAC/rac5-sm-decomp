/* RAC5 role
 * Symbol: func_192640
 * Name: InitBurstParameters
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Clears the shared direction and sets its fourth component to one.
 *   Initializes seven particle parameters starting with 0.048 when given a nonnull
 *   object and ID 0xFFFF.
 * Evidence: func_192750 supplies the sentinel. func_191498 passes D_0038E508 to
 *   func_1C35F0 for a colored burst. The individual parameter names are unknown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x193AD0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Tune195950 {
    float f[7];
};

extern float D_0038E4F8[4];
extern struct Tune195950 D_0038E508;

extern float powf(float x, float y);
extern void *memset(void *dst, int c, unsigned int n);

void func_192640(void *obj, int id)
{
    struct Tune195950 t;
    struct Tune195950 *dst;

    if (id == 0xFFFF && obj != 0) {
        dst = &D_0038E508;
        D_0038E4F8[0] = 0.0f;
        D_0038E4F8[1] = 0.0f;
        D_0038E4F8[2] = 0.0f;
        D_0038E4F8[3] = 1.0f;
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
