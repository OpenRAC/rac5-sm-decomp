/* LEVEL_17:0x0FD6E0 -- copy of the LEVEL_01_11DD10.c source, with this module's local names: test whether a point lies within distance r*s of a box given by its centre, half extents and three axes. */
extern float fabsf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

static __inline__ float Dot(Vec3 *d, float *a)
{
    return d->x * a[0] + d->y * a[1] + d->z * a[2];
}

static __inline__ float Out(float v)
{
    return (v + fabsf(v)) * 0.5f;
}
int func_11DD10(float *p, float *c, float *e, float *ax, float *ay, float *az, float r, float s)
{
    Vec3 d;
    float a, b, k;

    d.x = p[0] - c[0];
    d.y = p[1] - c[1];
    d.z = p[2] - c[2];
    a = fabsf(Dot(&d, ax));
    b = fabsf(Dot(&d, ay));
    k = fabsf(Dot(&d, az));
    a -= e[0] * s;
    b -= e[1] * s;
    k -= e[2] * s;
    a = Out(a);
    b = Out(b);
    k = Out(k);
    r = r * s;
    if (a * a + b * b + k * k < r) {
        return 1;
    }
    return 0;
}
