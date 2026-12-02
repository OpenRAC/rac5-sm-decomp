/* USA LEVEL_03.REL:0x1C2DA0. Retained C candidate.
 * gnu-ee-trial-divpad/gnu-ee-trial -O2 -G0. 272/292 bytes, 67 differing
 * words, first at +0x14 at each of 3 isolated placements. Recover the float
 * clamp's addressable values and early all-ones return layout.
 */
typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x2C];
    unsigned int color;
} Obj;

extern char *func_001200(void);
extern unsigned int func_203908(float value);

static __inline__ float *clamp(float *value, float *lo, float *hi)
{
    if (*value < *lo)
        return lo;
    if (*value > *hi)
        return hi;
    return value;
}

unsigned int func_1C2DA0(Obj *obj)
{
    Obj *target = (Obj *)func_001200();
    float d2;
    float value;
    float lo;
    float hi;
    float x, y, z;
    unsigned int color;

    if (target == 0)
        return 0xFFFFFFFFu;

    x = target->pos[0] - obj->pos[0];
    y = target->pos[1] - obj->pos[1];
    z = target->pos[2] - obj->pos[2];
    d2 = x*x + y*y + z*z;
    if (d2 > 12.25f)
        return 0xFFFFFFFFu;

    value = (d2 - 4.0f) / 8.25f;
    lo = 0.0f;
    hi = 1.0f;
    value = *clamp(&value, &lo, &hi);
    color = (func_203908(value * 255.0f) << 24) | 0xFFFFFF;
    obj->color = color;
    return color;
}
