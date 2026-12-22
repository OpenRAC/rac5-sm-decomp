/* RAC5 role
 * Symbol: func_048718
 * Name: UpdatePlayerFadeMeter
 * Kind: descriptive
 * Subsystem: Multiplayer / Players
 * Confidence: medium
 * Behavior: Raises a meter of the player at three units per time step up to
 *   100 while the word at offset 0x5D8 is set, or lowers it at 1.3 units per
 *   time step down to 0, and publishes it through func_11C7E0. When the meter
 *   is full, or D_001A22B8 is set, it runs func_0385E0 and stops the running
 *   sound; while the meter is not zero it tints a linked object between white
 *   and blue-magenta shades. It also picks one of four sounds from the meter
 *   level and starts, swaps or stops it. Returns nothing.
 * Evidence: func_073518 is the sound start with four float parameters taken
 *   from the sound record, and func_073680 stops the handle kept at offset
 *   0xB34. The table D_001A2158 is indexed by the step at offset 0xB38, chosen
 *   by the limits 33.33, 66.66 and 100. What the meter stands for in the game
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x048718; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x048718 */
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

extern float D_001E062C;
extern unsigned char D_001A22B8;
extern Snd *D_001A2158[];
extern Snd *D_001A2164;

extern void func_11C7E0(int a, int b, unsigned char c, float x, float y);
extern void func_0385E0(Obj *o, int a);
extern void func_073680(int h);
extern unsigned func_196D18(float f);
extern void func_06A7A8(int a, unsigned c, int b, int d);
extern void func_073518(int a, Snd *s, float a0, float a1, float a2, float a3, int *h, int z1, int z2, int z3, int z4, int z5);

static inline float *MinP(float *a, float *b)
{
    return *a < *b ? a : b;
}

static inline float *MaxP(float *a, float *b)
{
    return *b < *a ? a : b;
}

void func_048718(Obj *o)
{
    float lim, zero, t;
    unsigned c;
    Snd *s;
    int prev;

    if (o->w5D8) {
        lim = 100.0f;
        o->cur = o->cur + D_001E062C * 3.0f;
        o->cur = *MinP(&o->cur, &lim);
        func_11C7E0(o->w0F4 - 1, 1, 30, o->max, o->cur);
    } else if (o->cur != 0.0f) {
        zero = 0.0f;
        o->cur = o->cur - D_001E062C * 1.3f;
        o->cur = *MaxP(&o->cur, &zero);
        func_11C7E0(o->w0F4 - 1, 1, 30, o->max, o->cur);
    }
    if (o->cur == 100.0f || D_001A22B8) {
        func_0385E0(o, 0x30);
        if (o->h) {
            func_073680(o->h);
            o->h = 0;
        }
        D_001A22B8 = 0;
    }
    if (o->cur != 0.0f) {
        t = o->cur / o->max;
        c = func_196D18(t * 0.0f + 255.0f) << 24;
        c |= func_196D18(t * -170.0f + 255.0f) << 16;
        c |= func_196D18(t * 0.0f + 255.0f) << 8;
        c |= func_196D18(t * -170.0f + 255.0f);
        func_06A7A8(o->w59C, c, 1, 0);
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
        s = o->step == -1 ? 0 : (Snd *)D_001A2158[o->step];
        if ((signed char)o->step == -1) {
            if (o->h) {
                func_073680(o->h);
                o->h = 0;
            }
        } else if ((signed char)o->step == 3) {
            if (o->h) {
                func_073680(o->h);
                o->h = 0;
            }
            if (D_001A2164)
                func_073518(o->w59C, D_001A2164, D_001A2164->f14, D_001A2164->f18, D_001A2164->f1c, D_001A2164->f20, 0, 0, 0, 0, 0, 1);
        } else if (o->h == 0 && s) {
            func_073518(o->w59C, s, s->f14, s->f18, s->f1c, s->f20, &o->h, 0, 0, 0, 0, 1);
        } else if (prev != (signed char)o->step && s) {
            func_073680(o->h);
            o->h = 0;
            func_073518(o->w59C, s, s->f14, s->f18, s->f1c, s->f20, &o->h, 0, 0, 0, 0, 1);
        }
    } else if (o->h) {
        func_073680(o->h);
        o->h = 0;
    }
}
