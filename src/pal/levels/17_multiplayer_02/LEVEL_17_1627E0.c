/* RAC5 role
 * Symbol: func_1627E0
 * Name: PulseHealthPickup
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Sets up the health effect once, then advances its phase by 0.0204 radians
 *   and pulses both tint values together.
 * Evidence: func_162940 calls this during the fall. Both colors keep RGB 0xFF8080 while
 *   a sine wave sets alpha between 35 and 255.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x163BA0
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

extern char D_001B15E0[];
extern char D_001B15F0[];
extern char D_001B1640[];
extern char D_001C8BC8[];
extern char D_001C8BF0[];

extern float fmodf(float x, float y);
extern float sinf(float x);
extern void func_181520(void **desc);
extern void func_181630(void *dst, void **desc, int n);
extern unsigned int func_18A360(float v);

static __inline__ float Wrap(float a)
{
    a = fmodf(a, 6.2831854820251465f);
    if (a < 0.0f) {
        a = a + 6.2831854820251465f;
    }
    return a;
}

void func_1627E0(Obj *o)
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
        d1[4] = D_001C8BC8;
        d1[2] = D_001B15E0;
        d1[0] = &fx->col_a;
        d1[1] = &fx->col_b;
        d1[3] = o;
        func_181520(d1);
        d2[1] = D_001B1640;
        d2[0] = D_001C8BF0;
        d2[3] = o;
        d2[2] = D_001B15F0;
        func_181630(fx->part, d2, 5);
        fx->ready = 1;
    }
    ang = Wrap(st->phase + 0.0204f);
    st->phase = ang;
    v = sinf(ang) * 110.0f + 145.0f;
    fx->col_a = (func_18A360(v) << 24) | 0xFF8080;
    fx->col_b = (func_18A360(v) << 24) | 0xFF8080;
}
