/* LEVEL_15:0x130BE8 -- method thunk: steps back to the owning object, asks a first helper with the squared and plain length of the first vector, and only when it passes forwards everything to a second helper together with the global record pointer. */
typedef struct Body {
    char pad00[0x34];
    float mn[3];
    float mx[3];
} Body;

typedef struct Obj {
    float m[12];
    char pad30[0x58 - 0x30];
    Body *body;
} Obj;

extern float sqrtf(float x);
extern float *D_002F3E14;
extern int func_0E1A68(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int func_0DB078(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1,
                                 float f12, float f13, void *t2, void *t3, float *s0);

unsigned char func_130BE8(void *a0, void *a1, void *a2, void *a3, char *sub, float *p5, float *p6,
                          float f12, float f13)
{
    Obj *o;
    Body *body;
    float *mn;
    float *mx;
    float len2;
    float len;
    int r;

    o = (Obj *)(sub - 0x5C);
    body = o->body;
    mn = body->mn;
    mx = body->mx;
    len2 = o->m[0] * o->m[0] + o->m[1] * o->m[1] + o->m[2] * o->m[2];
    len = sqrtf(len2);
    if ((unsigned char)func_0E1A68(mn, mx, o->m, (float *)(sub - 0x50), (float *)(sub - 0x44), (float *)(sub - 0x38), p5, p6, f12, len2, f13 * len) == 0) {
        r = 0;
    } else {
        r = func_0DB078(a0, a1, a2, a3, p5, p6, f12, f13, body, o, D_002F3E14);
    }
    return r;
}
