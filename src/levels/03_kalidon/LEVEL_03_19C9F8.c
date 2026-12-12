/* LEVEL_03:0x19C9F8 -- counts down a record timer, reacting to state changes, and clamps it */
typedef struct { char pad00[0x4C]; float timer; } Sub;
typedef struct { char pad00[0x40]; struct { char pad[0x24]; unsigned int key; } *info; } Hit;
typedef struct { char pad00[0x45]; unsigned char state; char pad46[0x54 - 0x46]; Sub *sub; } Obj;

extern float D_002216E0;
extern void func_1A24F0(Obj *o);
extern void func_19FDD0(Obj *o, int n);

static __inline__ float *ClampP(float *v, float *lo, float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

int func_19C9F8(Obj *o, float dt, int a2, int a3, int a4, int a5, Hit *hit)
{
    Sub *s = o->sub;
    float lo;
    float v;
    float *t;
    int r;

    if (s->timer <= 0.0f) {
        return 1;
    }
    if ((unsigned int)(o->state - 6) >= 0x1E) {
        return 1;
    }
    if (hit != 0 && hit->info->key == 0xE70C9C6C && (unsigned int)(o->state - 0x13) < 7) {
        func_1A24F0(o);
        func_19FDD0(o, 0x1B);
    }
    if (o->state == 0x13) {
        func_19FDD0(o, 0x15);
    }
    t = &s->timer;
    *t = *t - dt;
    lo = 0.0f;
    v = *ClampP(t, &lo, &D_002216E0);
    s->timer = v;
    r = 2;
    if (v == 0.0f) {
        r = 3;
    }
    return r;
}
