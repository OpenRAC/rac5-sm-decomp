/* RAC5 role
 * Symbol: func_03D7F8
 * Name: AdvanceDirectionBlend
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Advances a capped phase and updates the stored direction.
 * Evidence: The position difference is normalized with a fallback for
 *   short vectors. The object type is unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x03D8E8
 */
extern float D_001DC7A0[3];
extern float D_001DC7D0[3];
extern char D_001DC770[];
extern char D_001DC7B0[];
extern float sqrtf(float value);
extern void func_105908(float t, float *out, char *a, float *dir);
extern void func_104520(char *a, char *b, float *c, char *d, char *e);

static __inline__ float *Min(float *a, float *b)
{
    if (*a < *b) {
        return a;
    }
    return b;
}

static __inline__ void Sub3(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ void NormOr(float *out, float *v, float *fallback)
{
    float len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 2.3841858e-07f) {
        out[0] = fallback[0];
        out[1] = fallback[1];
        out[2] = fallback[2];
    } else {
        float k = 1.0f / sqrtf(len2);
        out[0] = k * v[0];
        out[1] = k * v[1];
        out[2] = k * v[2];
    }
}

void func_03D7F8(char *obj)
{
    float d[3];
    float dir[3];
    float out[3];
    float a;
    float b;
    float t;
    float *dst;

    a = *(float *)(D_001DC770 + 0x80) + (2.0f / 25);
    b = 1.0f;
    t = *Min(&a, &b);
    *(float *)(D_001DC770 + 0x80) = t;
    Sub3(d, (float *)(obj + 0x30), D_001DC7A0);
    NormOr(dir, d, D_001DC7D0);
    func_105908(t, out, D_001DC770 + 0x20, dir);
    func_104520(D_001DC7B0, D_001DC7B0 + 0x10, out, D_001DC770 + 0x10, D_001DC770);
    dst = (float *)(D_001DC7B0 + 0x20);
    dst[0] = out[0];
    dst[1] = out[1];
    dst[2] = out[2];
}
