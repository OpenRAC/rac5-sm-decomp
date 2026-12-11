/* LEVEL_17:0x150D40 -- when the target faces the object and the object is within the range of the reference point, fades the slot's value down, otherwise fades it up, then raises the done flag */
typedef struct Target {
    char pad00[0x20];
    float dir[4];
    float pos[3];
} Target;

typedef struct Obj {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x1C];
    char *data;
    char pad5C[8];
    unsigned int flags;
} Obj;

typedef struct Link {
    char pad00[4];
    Target *target;
    int index;
} Link;

extern char D_001D5390[];

extern int func_014280(unsigned int *w, float *v, float lim, float d);
extern int func_014330(unsigned int *w, float *v, float lim, float d);

static __inline__ void Vec_Sub(float *r, float *a, float *b)
{
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
    r[2] = a[2] - b[2];
}

static __inline__ float Vec_Dot(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ float Vec_Dist2(float *a, float *b)
{
    float x = a[0] - b[0];
    float y = a[1] - b[1];
    float z = a[2] - b[2];
    return x * x + y * y + z * z;
}

static __inline__ float *Hero_Pos(void)
{
    char *p = D_001D5390;
    return (float *)(p + 0x30);
}

void func_150D40(Obj *o, Link *l, float rate)
{
    Target *t = l->target;
    int idx = l->index;
    char *data;
    float v[3];

    data = o->data;
    if (t == 0)
        return;
    if (!(o->flags & 0x200))
        return;
    Vec_Sub(v, o->pos, t->pos);
    if (Vec_Dot(v, t->dir) > 0.0f
        && Vec_Dot(v, v) < Vec_Dist2(Hero_Pos(), t->pos) * (0.4f * 0.4f)) {
        (data + idx)[0x65] = 1;
        func_014280((unsigned int *)(data + 0x5C + idx * 4), (float *)(data + 0x10 + idx * 4), 0.4f, rate * 1.2f);
    } else {
        if (func_014330((unsigned int *)(data + 0x5C + idx * 4), (float *)(data + 0x10 + idx * 4), 1.0f, rate * 1.2f) != 0)
            (data + idx)[0x65] = 0;
    }
    data[0x67] = 1;
}
