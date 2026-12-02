/* LEVEL_15:0x019448 -- placement copy of LEVEL_01_01DB40.c: tests a displaced position, and if blocked asks a second helper with the axis length of a matrix row set. */

extern float sqrtf(float x);
extern int func_0182D0(float *mn, float *mx, float *m, float *x, float s, float e);
extern int func_0E1A68(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);

static __inline__ int Second(void *a0, void *a1, float *m, float *base, float *dir, float p2,
                             float p3)
{
    float len2;
    float len;

    len2 = m[0] * m[0] + m[1] * m[1] + m[2] * m[2];
    len = sqrtf(len2);
    return (unsigned char)func_0E1A68(a0, a1, m, m + 4, m + 8, m + 12, base, dir, p2, len2, p3 * len);
}

int func_019448(float *a0, float *a1, float *m, float *base, float *dir, float p1, float p2, float p3,
                float p4)
{
    float vec[3];

    vec[0] = base[0] + dir[0] * p2;
    vec[1] = base[1] + dir[1] * p2;
    vec[2] = base[2] + dir[2] * p2;
    if (func_0182D0(a0, a1, m, vec, p1, p4) != 0 || Second(a0, a1, m, base, dir, p2, p3) != 0) {
        return 1;
    }
    return 0;
}
