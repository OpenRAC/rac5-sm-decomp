/* RAC5 role
 * Symbol: func_041D40
 * Name: UpdatePlayerFadeMeter
 * Kind: descriptive
 * Subsystem: Multiplayer / Players
 * Confidence: medium
 * Behavior: Raises a meter of the player at three units per time step up to
 *   100 while the word at offset 0x5D8 is set, or lowers it at 1.3 units per
 *   time step down to 0, and publishes it through func_0EEB88. When the meter
 *   is full, or D_00104998 is set, it runs func_032700 and stops the running
 *   sound; while the meter is not zero it tints a linked object between white
 *   and blue-magenta shades. It also picks one of four sounds from the meter
 *   level and starts, swaps or stops it. Returns nothing.
 * Evidence: func_0624D8 is the sound start with four float parameters taken
 *   from the sound record, and func_062640 stops the handle kept at offset
 *   0xB34. The table D_00104838 is indexed by the step at offset 0xB38, chosen
 *   by the limits 33.33, 66.66 and 100. What the meter stands for in the game
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x041D40; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x041D40 */
typedef struct Snd {
    unsigned char pad00[0x14];
    float f14, f18, f1c, f20;
} Snd;
typedef struct Obj {
    unsigned char pad00[0xF4];
    int w0F4;
    unsigned char pad0F8[0x59C - 0xF8];
    int w59C;
    unsigned char pad5A0[0x5D8 - 0x5A0];
    int w5D8;
    unsigned char pad5DC[0xB28 - 0x5DC];
    float cur;
    float max;
    unsigned char padB30[4];
    int h;
    signed char step;
} Obj;

extern float D_00137FAC;
extern unsigned char D_00104998;
extern Snd *D_00104838[];
extern Snd *D_00104844;

extern void func_0EEB88(int a, int b, unsigned char c, float x, float y);
extern void func_032700(Obj *o, int a);
extern void func_062640(int h);
extern unsigned func_0F9448(float f);
extern void func_059A00(int a, unsigned c, int b, int d);
extern void func_0624D8(int a, Snd *s, float a0, float a1, float a2, float a3, int *h, int z1, int z2, int z3, int z4, int z5);

static inline float *MinP(float *a, float *b)
{
    return *a < *b ? a : b;
}

static inline float *MaxP(float *a, float *b)
{
    return *b < *a ? a : b;
}

void func_041D40(Obj *o)
{
    float lim, zero, t;
    unsigned c;
    Snd *s;
    int prev;

    if (o->w5D8) {
        lim = 100.0f;
        o->cur = o->cur + D_00137FAC * 3.0f;
        o->cur = *MinP(&o->cur, &lim);
        func_0EEB88(o->w0F4 - 1, 1, 30, o->max, o->cur);
    } else if (o->cur != 0.0f) {
        zero = 0.0f;
        o->cur = o->cur - D_00137FAC * 1.3f;
        o->cur = *MaxP(&o->cur, &zero);
        func_0EEB88(o->w0F4 - 1, 1, 30, o->max, o->cur);
    }
    if (o->cur == 100.0f || D_00104998) {
        func_032700(o, 0x30);
        if (o->h) {
            func_062640(o->h);
            o->h = 0;
        }
        D_00104998 = 0;
    }
    if (o->cur != 0.0f) {
        t = o->cur / o->max;
        c = func_0F9448(t * 0.0f + 255.0f) << 24;
        c |= func_0F9448(t * -170.0f + 255.0f) << 16;
        c |= func_0F9448(t * 0.0f + 255.0f) << 8;
        c |= func_0F9448(t * -170.0f + 255.0f);
        func_059A00(o->w59C, c, 1, 0);
    }
    if (o->w5D8) {
        prev = (unsigned char)o->step;
        if (o->cur == 0.0f)
            o->step = -1;
        else if (o->cur < 33.33f)
            o->step = 0;
        else if (33.33f  <= o->cur && o->cur < 66.66f)
            o->step = 1;
        else if (66.66f  <= o->cur && o->cur < 100.0f)
            o->step = 2;
        else
            o->step = 3;
        s = o->step == -1 ? 0 : (Snd *)D_00104838[o->step];
        if ((signed char)o->step == -1) {
            if (o->h) {
                func_062640(o->h);
                o->h = 0;
            }
        } else if ((signed char)o->step == 3) {
            if (o->h) {
                func_062640(o->h);
                o->h = 0;
            }
            if (D_00104844)
                func_0624D8(o->w59C, D_00104844, D_00104844->f14, D_00104844->f18, D_00104844->f1c, D_00104844->f20, 0, 0, 0, 0, 0, 1);
        } else if (o->h == 0 && s) {
            func_0624D8(o->w59C, s, s->f14, s->f18, s->f1c, s->f20, &o->h, 0, 0, 0, 0, 1);
        } else if (prev != (signed char)o->step && s) {
            func_062640(o->h);
            o->h = 0;
            func_0624D8(o->w59C, s, s->f14, s->f18, s->f1c, s->f20, &o->h, 0, 0, 0, 0, 1);
        }
    } else if (o->h) {
        func_062640(o->h);
        o->h = 0;
    }
}
