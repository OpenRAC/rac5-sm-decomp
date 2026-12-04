/* LEVEL_19:0x17A988 -- tests whether any of two players' objects is near an object's position and otherwise runs a collision query. */
typedef struct Vec3 {
    float x, y, z;
} V3;
typedef struct {
    V3 xyz;
    float w;
} V4;
typedef struct {
    float limit;
    char pad4[0x10];
    char *link;
} Info;
typedef struct {
    char pad0[0x30];
    V4 pos;
    char pad40[0x54 - 0x40];
    Info *info;
    char pad58[0x70 - 0x58];
    float t;
} Obj;
typedef struct {
    char pad0[0x59C];
    Obj *obj;
} Player;

extern void *func_113490(int index);
extern void func_1262A8(void);
extern int func_01D418(struct Vec3 *projected, struct Vec3 *adjusted,
                       struct Vec3 *position, int a, int b, float radius);

static __inline__ void Copy4(V4 *d, V4 *s)
{
    d->xyz.x = s->xyz.x;
    d->xyz.y = s->xyz.y;
    d->xyz.z = s->xyz.z;
    d->w = s->w;
}

static __inline__ void Sub(V3 *r, V4 *a, V4 *b)
{
    r->x = a->xyz.x - b->xyz.x;
    r->y = a->xyz.y - b->xyz.y;
    r->z = a->xyz.z - b->xyz.z;
}

int func_17A988(Obj *o)
{
    Info *info = o->info;
    V4 cur;
    V3 d;
    Player *p;
    Obj *q;
    unsigned int i;

    if (info->limit <= o->t)
        return 1;
    for (i = 0; i < 2; i++) {
        p = func_113490(i);
        if (p == 0)
            continue;
        q = p->obj;
        if (q == 0)
            continue;
        Copy4(&cur, &q->pos);
        cur.xyz.y += 0.75f;
        Sub(&d, &cur, &o->pos);
        if (d.x * d.x + d.y * d.y + d.z * d.z < 0.4f)
            return 1;
    }
    ((void (*)(char *, int, int))func_1262A8)(info->link, -1, 8);
    if (func_01D418(&o->pos.xyz, &cur.xyz, &o->pos.xyz, 0x28, 0, 0.2f))
        return 1;
    ((void (*)(char *, int, int))func_1262A8)(info->link, -9, 0);
    return 0;
}
