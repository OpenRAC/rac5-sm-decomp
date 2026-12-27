/* RAC5 role
 * Symbol: func_180460
 * Name: UpdateObjectBrightness
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: high
 * Behavior: Brightens by 0.01 toward white in state zero. States one and two dim by
 *   0.02 down to half brightness. Counts nonzero states down.
 * Evidence: The scaled brightness fills all three color channels equally and alpha
 *   stays at 255.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1817E0
 */
typedef struct { char pad0[8]; float f8; } Inner;
typedef struct {
    char pad0[0x45];
    unsigned char b45;
    char pad46[0x58 - 0x46];
    Inner *inner;
    char pad5C[0x68 - 0x5C];
    unsigned int w68;
} Obj;

static __inline__ float *MinPtr(float *a, float *b)
{
    if (*a < *b)
        return a;
    return b;
}

static __inline__ float *MaxPtr(float *a, float *b)
{
    if (*b < *a)
        return a;
    return b;
}

void func_180460(Obj *o)
{
    Inner *in = o->inner;
    float a, b, c, d;
    unsigned int k;

    switch (o->b45) {
    case 0:
        a = in->f8 + (1.0f / 100.0f);
        b = 1.0f;
        in->f8 = *MinPtr(&a, &b);
        break;
    case 1:
    case 2:
        c = in->f8 - (1.0f / 50.0f);
        d = 0.5f;
        in->f8 = *MaxPtr(&c, &d);
        break;
    }
    k = (int)(in->f8 * 255.0f) & 0xFF;
    {
        unsigned int hi = k << 16;
        unsigned int mid = k << 8 | 0xFF000000;
        o->w68 = hi | mid | k;
    }
    if (o->b45 != 0)
        o->b45--;
}
