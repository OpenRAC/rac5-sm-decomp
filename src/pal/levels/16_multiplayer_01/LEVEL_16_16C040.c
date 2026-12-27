/* RAC5 role
 * Symbol: func_16C040
 * Name: PulseHealthPickup
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Sets up the health effect once, then advances its phase by 0.0204 radians
 *   and pulses both tint values together.
 * Evidence: func_16C1A0 calls this during the fall. Both colors keep RGB 0xFF8080 while
 *   a sine wave sets alpha between 35 and 255.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x16D398
 */
typedef struct {
    char pad_00[0x28];
    char part[0x34];
    unsigned int col_a;
    unsigned int col_b;
    unsigned char ready;
} Fx;

typedef struct {
    char pad_00[0x14];
    float phase;
} State;

typedef struct {
    char pad_00[0x54];
    State *state;
    Fx *fx;
} Obj;

extern char D_001BE0A8[];
extern char D_001BE0B8[];
extern char D_001BE108[];
extern char D_001D6FA8[];
extern char D_001D6FD0[];

extern float fmodf(float x, float y);
extern float sinf(float x);
extern void func_18DED8(void **desc);
extern void func_18DFE8(void *dst, void **desc, int n);
extern unsigned int func_196D18(float v);

static __inline__ float Wrap(float a)
{
    a = fmodf(a, 6.2831854820251465f);
    if (a < 0.0f) {
        a = a + 6.2831854820251465f;
    }
    return a;
}

void func_16C040(Obj *o)
{
    Fx *fx;
    State *st;
    void *d1[5];
    void *d2[4];
    float ang;
    float v;

    fx = o->fx;
    st = o->state;
    if (fx->ready == 0) {
        d1[4] = D_001D6FA8;
        d1[2] = D_001BE0A8;
        d1[0] = &fx->col_a;
        d1[1] = &fx->col_b;
        d1[3] = o;
        func_18DED8(d1);
        d2[1] = D_001BE108;
        d2[0] = D_001D6FD0;
        d2[3] = o;
        d2[2] = D_001BE0B8;
        func_18DFE8(fx->part, d2, 5);
        fx->ready = 1;
    }
    ang = Wrap(st->phase + 0.0204f);
    st->phase = ang;
    v = sinf(ang) * 110.0f + 145.0f;
    fx->col_a = (func_196D18(v) << 24) | 0xFF8080;
    fx->col_b = (func_196D18(v) << 24) | 0xFF8080;
}
