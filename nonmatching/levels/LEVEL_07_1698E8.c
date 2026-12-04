/* USA LEVEL_07_1698E8, 2 December 2026.
 * gnu-ee-trial-divpad links 368/368 bytes with 26 differing words from +0x08.
 * Reopen with evidence for the vector subtraction and normalized component
 * lifetimes across the collision query.
 */
extern float sqrtf(float x);
extern int func_0213A0(float len, float *t, float *hit, float *start, float *dir, int mask, int a, int b);

typedef struct {
    char pad_00[0x38];
    float z_38;
    char pad_3C[0x34];
    float x_70;
} Src;

typedef struct {
    char pad_00[0xA0];
    float p[3];
    char pad_AC[0x20];
    float o[3];
} Out;

static __inline__ float Normalize3(float *d)
{
    float len2;
    float len;
    float inv;

    len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (len2 < 2.384185791015625e-07f) {
        return 0.0f;
    } else {
        len = sqrtf(len2);
        inv = 1.0f / len;
        d[0] = d[0] * inv;
        d[2] = d[2] * inv;
        d[1] = d[1] * inv;
    }
    return len;
}

void func_1698E8(Src *src, Out *out)
{
    float start[4];
    float d[4];
    float hit[8];
    float t;
    float len;
    float z;
    float *p;
    float *q;

    p = out->p;
    q = out->o;
    out->p[0] = src->x_70;
    p[1] = 26.0f;
    z = src->z_38;
    p[2] = z;
    start[0] = q[0];
    d[0] = out->p[0] - start[0];
    start[1] = q[1];
    d[1] = 26.0f - start[1];
    start[2] = q[2];
    d[2] = z - start[2];
    len = Normalize3(d);
    t = 0.0f;
    if (func_0213A0(len, &t, hit, start, d, 0x868, 0, 0)) {
        p[0] = start[0] + d[0] * t;
        p[1] = start[1] + d[1] * t;
        p[2] = start[2] + d[2] * t;
    }
}
