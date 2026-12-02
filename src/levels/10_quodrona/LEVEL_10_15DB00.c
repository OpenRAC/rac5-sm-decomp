/* LEVEL_10:0x15DB00 -- placement copy of LEVEL_01_1644F0.c: notifies nearby objects of an event at a point. */
typedef struct Obj Obj;

typedef struct {
    char pad0[0x20];
    int (*fn)(Obj *o, int a, int b, float *pos, float f, float *dir, Obj *src);
} VTable;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

typedef struct {
    char pad0[0x59C];
    Obj *owner;
} Root;

typedef struct {
    Root *root;
    char pad4[4];
    int idx;
} Info;

struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad3C[4];
    VTable *vt;
    char pad44[0x14];
    Info *info;
};

/* The attack damage table: 259 entries of 16 bytes (kind, damage, element, hit class). */
extern DamageInfo D_00221CE8[];
extern unsigned int func_01BA68(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);
extern int func_015F60(Root *r, int a, Obj *o, int ret);
extern float sqrtf(float);

void func_15DB00(Obj *a, float *p)
{
    Obj *list[16];
    Info *info = a->info;
    unsigned int n;
    unsigned int i;

    n = func_01BA68(list, 0x10, p, 0x129, 0x101, 2.0f, 0x36, 1);
    for (i = 0; i < n; i++) {
        Obj *o = list[i];
        DamageInfo *e;
        float d[3];
        float len;
        float *op;
        float inv;
        float f;
        int r;

        if (o == a->info->root->owner)
            continue;
        if (!o->vt->fn)
            continue;
        op = o->pos;
        d[0] = p[0] - op[0];
        d[1] = p[1] - op[1];
        d[2] = p[2] - op[2];
        len = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        if (!(len < 0x1p-22f)) {
            inv = 1.0f / sqrtf(len);
            d[0] = d[0] * inv;
            d[1] = d[1] * inv;
            d[2] = d[2] * inv;
        }
        e = (DamageInfo *)((char *)D_00221CE8 + ((info->idx + 0xAE) << 4));
        switch (e->kind) {
        case 0:
        case 1:
            f = e->damage;
            break;
        case 2:
            f = e->damage * 0.5f;
            break;
        default:
            f = e->damage;
            break;
        }
        r = o->vt->fn(o, e->element, e->hitClass, a->pos, f, d, a);
        func_015F60(a->info->root, 9, o, r);
    }
}
