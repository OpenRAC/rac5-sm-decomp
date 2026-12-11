/* LEVEL_02:0x0F0B70 -- places an orbiting effect object around its target using cos/sin of an angle, or releases it and its sub-object when the target is gone. */
extern float cosf(float x);
extern float sinf(float x);

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Tgt {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x45 - 0x3C];
    unsigned char state_45;
    char pad_46[0x64 - 0x46];
    unsigned int flags_64;
} Tgt;

typedef struct Sub {
    char pad_00[0xC];
    Vec3 pos;
} Sub;

typedef struct Motion {
    Vec3 a;
    Tgt *tgt;
    Vec3 b;
    float ang;
    Sub *sub;
    float dang;
} Motion;

typedef struct Obj {
    char pad_00[0xC];
    Vec3 pos;
    char pad_18[0xC];
    Motion m;
} Obj;

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_0020B358;
extern void func_09DF10(void *p);

static __inline__ void Release(void *p)
{
    if (p != 0) {
        if (p == D_0020B358.record) {
            D_0020B358.record = 0;
        } else {
            func_09DF10(p);
        }
    }
}

/* Releases an object owned by the effect, clearing the active record instead when it is that record. */
#define RELEASE_OBJECT(p)                     \
    do {                                      \
        if ((p) != 0) {                       \
            if ((p) != D_0020B358.record) {   \
                func_09DF10(p);               \
            } else {                          \
                D_0020B358.record = 0;        \
            }                                 \
        }                                     \
    } while (0)

static __inline__ void Copy3(Vec3 *d, Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *base, Vec3 *dir, float k)
{
    d->x = base->x + dir->x * k;
    d->y = base->y + dir->y * k;
    d->z = base->z + dir->z * k;
}

void func_0F0B70(Obj *o)
{
    Motion *m = &o->m;
    float c;
    float s;

    if (((m->tgt->flags_64 >> 1) & 3) != 0 || m->tgt->state_45 == 1) {
        Release(m->sub);
        m->sub = 0;
        RELEASE_OBJECT(o);
        return;
    }
    c = cosf(m->ang);
    AddScaled(&o->pos, &m->tgt->pos, &m->a, c);
    s = sinf(m->ang);
    AddScaled(&o->pos, &o->pos, &m->b, s);
    Copy3(&m->sub->pos, &o->pos);
    m->ang = m->ang + m->dang;
}
