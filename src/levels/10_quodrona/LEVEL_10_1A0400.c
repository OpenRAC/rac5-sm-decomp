/* RAC5 role
 * Symbol: func_1A0400
 * Name: StartRandomTrailEffect
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Sets up an effect slot of an object: it stores two given points,
 *   the object's position and a point two direction vectors ahead of it. A
 *   second anchor is put at a random angle on a circle of radius 20 around the
 *   first point and shifted by a shared offset vector. The lifetime is random
 *   between 60 and 90, and a sound is started when a sound is loaded and none
 *   is active in the slot.
 * Evidence: The circle comes from cosf and sinf of a random angle and
 *   D_00220E08 is added with factor 20. The slot is initialised by func_078878
 *   with the name at D_0022E5A0. Which effect the slot draws is still unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A0400; one complete USA placement
 */

/* LEVEL_10.REL:0x1A0400 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0x28];
    Vec3 a;
    Vec3 b;
    char pad40[0x5C - 0x40];
    Vec3 c;
    Vec3 d;
    Vec3 e;
    Vec3 f;
    float g;
    int h;
    int i;
} Slot;

typedef struct {
    char pad0[0x20];
    Vec3 u;
    char pad2c[4];
    Vec3 w;
    char pad3c[0x45 - 0x3C];
    unsigned char flag;
    char pad46[0x58 - 0x46];
    Slot *slot;
    char pad5c[0x70 - 0x5C];
    float t;
} Obj;

typedef struct {
    char pad0[0x14];
    float f[4];
} Cfg;

extern char D_0022E5A0[];
extern Vec3 D_00220E08;
extern Cfg *D_00211814;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void func_078878(Slot *s, int a, int b, int c, char *name);
extern void func_081000(Obj *o, Cfg *sound, int *handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled3(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ float RandUnit(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ void StartSound(Obj *o, Cfg *cfg, Slot *s)
{
    if (cfg != 0 && s->i == 0)
        func_081000(o, cfg, &s->i, 0, 0, 0, 0, 1, cfg->f[0], cfg->f[1], cfg->f[2], cfg->f[3]);
}

void func_1A0400(Obj *o, int a, Vec3 *p, Vec3 *q)
{
    Slot *s;
    float ang;
    float k;
    Vec3 *e;

    s = o->slot;
    e = &s->e;
    func_078878(s, 4, 0x47, 0x48, D_0022E5A0);
    k = 30.0f;
    Copy3(&s->a, p);
    Copy3(&s->b, q);
    Copy3(&s->c, &o->w);
    Copy3(&s->f, &s->a);
    AddScaled3(&s->d, &s->c, &o->u, 2.0f);
    ang = RandUnit() * 2.0f * 3.1415927f;
    e->x = cosf(ang);
    e->z = sinf(ang);
    s->e.y = 0.0f;
    AddScaled3(e, &s->f, e, 20.0f);
    AddScaled3(e, e, &D_00220E08, 20.0f);
    o->t = RandUnit() * k + 60.0f;
    s->g = o->t;
    o->flag = 0;
    s->h = a;
    if (o != 0)
        StartSound(o, D_00211814, s);
}
