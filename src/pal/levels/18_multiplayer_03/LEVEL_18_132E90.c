/* RAC5 role
 * Symbol: func_132E90
 * Name: ResetEffectState
 * Kind: descriptive
 * Subsystem: Object effects
 * Confidence: medium
 * Behavior: Decrements a counter for the matching class and sets the object
 *   to state 8 after starting an effect.
 * Evidence: func_021710 supplies the counter and func_06F370 runs before the
 *   state write. The class name is unknown.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x134120
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Src133DE8 {
    char pad0[0xF8];
    int wF8;
    char padFC[0x174];
    float f270;
};

struct Fx133DE8 {
    struct Src133DE8 *p0;
    float f04;
    int w08;
    float f0C;
};

struct Cnt133DE8 {
    char pad0[0x40];
    int w40;
};

struct Key133DE8 {
    char pad0[0x24];
    int w24;
};

struct Obj133DE8 {
    char pad0[0x40];
    struct Key133DE8 *p40;
    char pad44;
    unsigned char b45;
    char pad46[0x12];
    struct Fx133DE8 *p58;
};

struct Flags133DE8 {
    char pad0[0xD];
    unsigned char b0D;
};

extern const int D_001D1A20;
extern struct Flags133DE8 D_001DFFB0;

extern struct Cnt133DE8 *func_021710(int a, int b);
extern void func_06F370(struct Obj133DE8 *o, int a, int b, int c, float f, float g);

void func_132E90(struct Obj133DE8 *o)
{
    struct Fx133DE8 *fx;
    struct Src133DE8 *src;
    struct Cnt133DE8 *c;

    if (o->p40->w24 == 0xEF38865E) {
        fx = o->p58;
        src = fx->p0;
        c = func_021710(3, src->wF8);
        c->w40 = c->w40 - 1;
        fx->f04 = (1.2000240087509155f / STEP);
        fx->f0C = (6.000119209289551f / STEP);
        if (src->f270 > 0.009999999776482582f) {
            fx->f0C = 0.41667497f;
        }
        fx->w08 = 3;
        func_06F370(o, 3, 0, 1, 0.10000000149011612f, 0.0f);
        o->b45 = 8;
        if (D_001D1A20 == 7 && (unsigned int)(D_001DFFB0.b0D - 1) < 0x3F) {
            D_001DFFB0.b0D = 0x80;
        } else if (D_001D1A20 == 9 && (unsigned int)(D_001DFFB0.b0D - 1) < 0x3F) {
            D_001DFFB0.b0D = 0x80;
        }
    }
}
