/* RAC5 role
 * Symbol: func_1766B8
 * Name: ApplyPositiveProjection
 * Kind: descriptive
 * Subsystem: Object motion
 * Confidence: medium
 * Behavior: Passes a positive projection of the object direction onto its
 *   owner axis to func_173128, clamped at zero.
 * Evidence: Dot3 reads the vectors at 0xCC and 0x20. The units are unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x177A10
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float fabsf(float x);

typedef struct {
    char pad[0xE4];
    int idx;
} Self;

extern void func_173128(Self *s, float k);

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

void func_1766B8(int unused, char *obj)
{
    float d;

    d = Dot3((float *)(obj + 0xCC), (float *)(*(char **)obj + 0x20)) * (6.0f / STEP);
    func_173128((Self *)obj, Max(d, 0.0f));
}
