/* LEVEL_21:0x130D50 -- placement copy of LEVEL_15_130D50.c: method thunk: steps back to the owning object, asks a first helper with the squared and plain length of the first matrix row and the bounds of its body, and only when it passes forwards the remaining arguments to a second helper together with the body, the object and the global record word. */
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
extern int func_0DB440(void *a0, void *a1, void *a2, void *a3, void *t0,
                       float f12, float f13, void *t1, void *t2, float *t3);

unsigned char func_130D50(void *a0, void *a1, void *a2, char *sub, float *p5, float *p6,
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
    if ((unsigned char)func_0E1A68(mn, mx, o->m, o->m + 3, o->m + 6, o->m + 9, p5, p6, f12, len2,
                                   f13 * len) == 0) {
        r = 0;
    } else {
        r = func_0DB440(a0, a1, a2, p5, p6, f12, f13, body, o, D_002F3E14);
    }
    return r;
}
