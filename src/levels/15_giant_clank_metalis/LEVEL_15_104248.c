/* LEVEL_15:0x104248 -- tests a swept contact against the world block and, when it hits, resolves it into the two caller result vectors and a local one. */
typedef struct Vec4 {
    float f[4];
} Vec4;

typedef struct CollisionMesh {
    char pad_00[0x34];
    float mins[3];
    float maxs[3];
} CollisionMesh;

extern CollisionMesh *D_002EDA40;
extern int func_0E1A68(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int func_0DA500(Vec4 * out0, Vec4 * out1, Vec4 * out2, float *g, float *h, float t, CollisionMesh * world, float * c, int zero);

unsigned char func_104248(Vec4 *o0, Vec4 *o1, float *base, float *a, float *b, float t)
{
    CollisionMesh *world = D_002EDA40;
    Vec4 out2;
    float *c = base - 0xDA;
    unsigned char ok;
    int ret;

    ok = func_0E1A68(world->mins, world->maxs, c, base - 0xD7, base - 0xD4, base - 0xD1, a, b, t, c[0] * c[0] + c[1] * c[1] + c[2] * c[2], 0.0f);
    if (ok == 0)
        ret = 0;
    else
        ret = func_0DA500(o0, o1, &out2, a, b, t, world, c, 0);
    return ret;
}
