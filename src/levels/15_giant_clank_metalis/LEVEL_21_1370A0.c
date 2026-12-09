/* USA LEVEL_21.REL copy of the LEVEL_15.REL source src/levels/15_giant_clank_metalis/LEVEL_15_1370A0.c
   (LEVEL_15.REL 0x1370A0, matched in PR #477), placed at 0x1370A0. Calls and data
   use this module's local addresses. */
struct Sub1370A0 {
    char pad0[0x64];
    int flags;
    unsigned int color;
};

struct Glob1370A0 {
    struct Sub1370A0 *sub;
    char pad4[0x144];
    float f148;
    float f14C;
    char pad150[4];
    float f154;
};

extern struct Glob1370A0 D_002F4F88;
extern float cosf(float x);

static __inline__ float Wrap(float a)
{
    if (3.1415927410125732f < a) {
        a -= 6.2831854820251465f;
    } else if (a < -3.1415927410125732f) {
        a += 6.2831854820251465f;
    }
    return a;
}

void func_1370A0(void)
{
    float t;
    float ang;
    float a;
    int c0;
    int c1;
    unsigned int col;
    struct Sub1370A0 *s;

    t = D_002F4F88.f148;
    s = D_002F4F88.sub;
    if (0.0f < t) {
        ang = D_002F4F88.f154;
        a = t * t * (cosf(ang) * 0.5f + 0.5f);
        s->flags |= 0x40;
        c1 = (int)((1.0f - a) * 255.0f + a * 255.0f);
        c0 = (int)((1.0f - a) * 255.0f + a * 0.0f);
        col = (c1 << 24) | (c0 << 16);
        col |= (c0 << 8);
        col |= c1;
        s->color = col;
        D_002F4F88.f148 = t - D_002F4F88.f14C;
        D_002F4F88.f154 = Wrap(ang);
    } else {
        s->color = 0xFFFFFFFF;
        s->flags &= ~0x40;
    }
}
