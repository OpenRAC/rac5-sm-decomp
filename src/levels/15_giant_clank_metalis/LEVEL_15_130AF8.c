/* LEVEL_15:0x130AF8 -- method of a part embedded in an object: asks func_0E1A68 whether the part's linked bodies touch (passing the squared length of the owner's velocity), and when they do runs the resolution step func_0DA500 into a local vector; returns whether it resolved. */
typedef struct CollisionMesh {
    char pad_00[0x34];
    float mins[3];
    float maxs[3];
} CollisionMesh;

struct Obj {
    float x;
    float y;
    float z;
    char pad0C[0x4C];
    CollisionMesh *f58;
};

extern int func_0E1A68(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int func_0DA500(float *a0, float *a1, float *a2, float *a3, float *t0, float f12, CollisionMesh *t1, struct Obj *t2, int t3);

unsigned char func_130AF8(float *a0, float *a1, char *self, float *a3, float *t0, float f)
{
    float v[4];
    struct Obj *o = (struct Obj *)(self - 0x5C);
    CollisionMesh *s1 = o->f58;
    float len2 = o->x * o->x + o->y * o->y + o->z * o->z;
    int r;

    if ((unsigned char)func_0E1A68(s1->mins, s1->maxs, (float *)o, (float *)(self - 0x50), (float *)(self - 0x44), (float *)(self - 0x38), a3, t0, f, len2, 0.0f) == 0) {
        r = 0;
    } else {
        r = func_0DA500(a0, a1, v, a3, t0, f, s1, o, 0);
    }
    return r;
}
