/* RAC5 role
 * Symbol: func_037968
 * Name: BlendDirectionToPoint
 * Kind: inferred
 * Subsystem: Camera
 * Confidence: low
 * Behavior: Advances a blend by 2/25 up to 1, takes the unit direction from a stored
 *   point to the object and stores the blended direction in a matrix.
 * Evidence: The body calls func_100150 with the blend and two directions, then
 *   func_0FEAC0. That the matrix belongs to the camera is an inference.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x037A48
 */
extern float D_0018A7B0;
extern float D_0018A760[3];
extern float D_0018A790[3];
extern char D_0018A730[];
extern char D_0018A770[];
extern float sqrtf(float value);
extern void func_100150(float t, float *out, char *a, float *dir);
extern void func_0FEAC0(char *a, char *b, float *c, char *d, char *e);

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

void func_037968(char *obj)
{
    float d[3];
    float dir[3];
    float out[3];
    float a;
    float b;
    float t;
    float *dst;

    a = D_0018A7B0 + (2.0f / 25);
    b = 1.0f;
    t = *Min(&a, &b);
    D_0018A7B0 = t;
    Sub3(d, (float *)(obj + 0x30), D_0018A760);
    NormOr(dir, d, D_0018A790);
    func_100150(t, out, D_0018A730 + 0x20, dir);
    func_0FEAC0(D_0018A770, D_0018A770 + 0x10, out, D_0018A730 + 0x10, D_0018A730);
    dst = (float *)(D_0018A770 + 0x20);
    dst[0] = out[0];
    dst[1] = out[1];
    dst[2] = out[2];
}
