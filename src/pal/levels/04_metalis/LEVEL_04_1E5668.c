/* RAC5 role
 * Symbol: func_1E5668
 * Name: InitTwoTuningRecords
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, resets
 *   two global records and fills the second with default values whose decay factors are
 *   for a step of 1/25 s.
 * Evidence: The body calls powf(0.95, 30/25) and powf(0.97, 30/25). The effect that
 *   reads the record is not known.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1E6AF0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float a, b, c, d, e, f, g, h, i, j;
    int k;
    float l, m;
    float n;
} Params;

typedef struct {
    int a, b, c;
    float d;
} Head;

extern Head D_003B3E30;
extern Params D_003B3E40;
extern void *memset(void *p, int c, unsigned n);
extern float powf(float x, float y);

void func_1E5668(int enable, int id)
{
    if (id == 0xFFFF && enable) {
        Params p;
        Params *dst = &D_003B3E40;

        D_003B3E30.a = 0;
        D_003B3E30.b = 0;
        D_003B3E30.c = 0;
        D_003B3E30.d = 1.0f;
        memset(&p, 0, sizeof(Params));
        p.a = 0.1f;
        p.b = 0.2f;
        p.c = 0.3f;
        p.d = 0.4f;
        p.e = 12.5f;
        p.f = 18.75f;
        p.g = (1.0f / 25);
        p.h = 0.12f;
        p.i = 0.0016f;
        p.j = (0.20943953096866608f * STEP);
        p.k = 0x7F7F7F7F;
        p.l = powf(0.949999988079071f, STEP);
        p.m = powf(0.9700000286102295f, STEP);
        *dst = p;
    }
}
