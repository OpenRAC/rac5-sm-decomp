/* USA LEVEL_01.REL:0x053C50, 1796-byte candidate.
 * GNU EE division-padding and block-move route at -O2 -G0 links 1840 bytes
 * at 20 reviewed placements. First differing word +0x00. The four parameter-record copies
 * differ in lowering and schedule. Retry with a qualified block-copy route
 * and verified types for the complete record.
 */
typedef struct {
    float values[16];
    unsigned int colors[2];
    int counts[2];
} EffectParameters;

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00238D80;
extern EffectParameters D_00238D90;
extern EffectParameters D_00238DE0;
extern EffectParameters D_00238E30;
extern EffectParameters D_00238E80;
extern void *memset(void *, int, unsigned int);
extern float powf(float, float);

static __inline__ void set_impact(EffectParameters *p, float start, float end,
                                  int minimum, int maximum)
{
    memset(p, 0, sizeof(*p));
    p->values[0] = 0.002f;
    p->values[1] = powf(1.0f, 1.0f);
    p->values[3] = 0.08000000566244125f;
    p->values[4] = 0.10000000894069672f;
    p->values[5] = 0.3f;
    p->values[6] = 0.4f;
    p->values[7] = 0.5f;
    p->values[8] = 0.6f;
    p->values[13] = start;
    p->values[14] = end;
    p->values[15] = 1.0f;
    p->colors[0] = 0xFFFFFFFFU;
    p->colors[1] = 0xFFFFBBBBU;
    p->counts[0] = minimum;
    p->counts[1] = maximum;
    p->values[2] = 0.3f;
}

static __inline__ void set_trail(EffectParameters *p, float first,
                                 int minimum, int maximum)
{
    memset(p, 0, sizeof(*p));
    p->values[1] = powf(0.97f, 1.0f);
    p->values[2] = first;
    p->values[3] = 0.04000000283122063f;
    p->values[4] = 0.06000000238418579f;
    p->values[5] = 0.4f;
    p->values[6] = 0.6f;
    p->values[8] = 1.2f;
    p->values[9] = -0.05000000447034836f;
    p->values[10] = 0.05000000447034836f;
    p->values[13] = 5.1f;
    p->values[14] = 10.2f;
    p->values[15] = 1.0f;
    p->colors[0] = 0x40FFFFFFU;
    p->colors[1] = 0x80FFFFFFU;
    p->counts[0] = minimum;
    p->counts[1] = maximum;
    p->values[7] = 1.0f;
}

void func_053C50(int enabled, int selector)
{
    EffectParameters parameters;

    if (selector == 0xFFFF && enabled != 0) {
        D_00238D80.x = 0.0f;
        D_00238D80.w = 1.0f;
        D_00238D80.y = 0.0f;
        D_00238D80.z = 0.0f;

        set_impact(&parameters, 15.0f, 30.0f, 15, 20);
        D_00238D90 = parameters;
        set_trail(&parameters, 0.1f, 3, 5);
        D_00238DE0 = parameters;
        set_impact(&parameters, 10.2f, 15.0f, 6, 12);
        D_00238E30 = parameters;
        set_trail(&parameters, 0.5f, 1, 1);
        D_00238E80 = parameters;
    }
}
