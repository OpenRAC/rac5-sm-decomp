/* RAC5 role
 * Symbol: func_1891B8
 * Name: DetonateAndDamageNearby
 * Kind: descriptive
 * Subsystem: Gadgets / Explosion
 * Confidence: high
 * Behavior: Detonates an object. It plays a sound and two effects at the
 *   object's position, applies a sound preset, then looks for up to 32 targets
 *   within the given radius. Every target that is not the owner, has a hit
 *   handler and is not protected is hit with entry 84 of the damage table,
 *   with the normalised direction from the target to the object, and the
 *   result is reported to the object's root record. A flag on the object's own
 *   body is set before and cleared after the work.
 * Evidence: func_01B7D8 fills the target list, func_016020 and func_038830
 *   filter it, and the hit handler is slot 0x20 of the target's method table.
 *   D_00202958 is the attack damage table; kind 2 halves the damage.
 *   func_015F48 receives the result. The exact meaning of flag 8 and of the
 *   effect ids is unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1891B8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1891B8 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x59C];
    Obj *owner;
} Root;

typedef struct {
    char pad_00[0xC];
    unsigned short flags;
} Body;

typedef struct {
    Root *root;
    Body body;
} Info;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Obj *target, int element, int hitClass, Vec3 *pos, Vec3 *dir, Obj *source, float damage);
} Methods;

struct Obj {
    char pad_00[0x10];
    Vec3 forward;
    char pad_1C[0x14];
    Vec3 pos;
    char pad_3C[4];
    Methods *methods;
    char pad_44[0x14];
    Info *info;
};

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

typedef struct {
    char pad_00[0x14];
    float setting[4];
} SoundPreset;

typedef struct {
    Vec3 pos;
    float a;
    float b;
    float spread;
    float c;
    char *d;
} Burst;

extern int D_001F25C4;
extern int D_001F25C8;
extern int D_001F25CC[1];
extern char D_001F2640[];
extern char D_001F2F00[];
extern char D_0020D440[];
/* The attack damage table: 259 entries of 16 bytes (kind, damage, element, hit class). */
extern DamageInfo D_00202958[];

extern void func_07D230(Obj *o, Vec3 *out, int a, int b);
extern void func_0EB810(unsigned int index, Vec3 *pos);
extern void func_1CA550(int a, int b, Burst *burst, int count, float f0, float f1);
extern void func_1BF388(int a, Vec3 *pos, Vec3 *dir, char *p, char *q);
extern SoundPreset *func_023530(unsigned int index);
extern void func_07D450(Obj *o, SoundPreset *sound, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern unsigned int func_01B7D8(Obj **list, int max, Vec3 *pos, int a, int b, int c, int d, float radius);
extern int func_016020(Obj *o);
extern int func_038830(Root *root, Obj *o);
extern int func_015F48(Root *root, int wanted, Obj *o, int result);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalise(Vec3 *v)
{
    float len = Dot(v, v);

    if (!(len < 0x1p-22f)) {
        float inv;

        len = Sqrt(len);
        inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void SetFlag(Body *body, int flag)
{
    body->flags |= flag;
}

static __inline__ void ClearFlag(Body *body, int flag)
{
    body->flags &= ~flag;
}

static __inline__ void EmitBurst(int a, int b, Burst *burst, int count, float spread)
{
    func_1CA550(a, b, burst, count, spread, spread);
}

static __inline__ void PlayPreset(Obj *o, SoundPreset *sound)
{
    if (sound)
        func_07D450(o, sound, 0, 0, 0, 0, 0, 1,
                    sound->setting[0], sound->setting[1], sound->setting[2], sound->setting[3]);
}

static __inline__ float GetDamage(DamageInfo *e)
{
    switch (e->kind) {
    case 0:
    case 1:
        return e->damage;
    case 2:
        return e->damage * 0.5f;
    default:
        return e->damage;
    }
}

static __inline__ int Hit(Obj *target, int index, Vec3 *pos, Vec3 *dir, Obj *source)
{
    DamageInfo *e;

    if (!target->methods->hit)
        return -1;
    e = &D_00202958[index];
    return target->methods->hit(target, e->element, e->hitClass, pos, dir, source, GetDamage(e));
}

void func_1891B8(Obj *o, float radius)
{
    Vec3 at;
    Burst burst;
    Obj *list[32];
    Info *info;
    unsigned int n;
    unsigned int i;

    func_07D230(o, &at, 0, 0);
    func_0EB810(7, &at);
    burst.spread = 0.0f;
    Copy(&burst.pos, &at);
    burst.d = D_0020D440;
    burst.a = 0.5f;
    burst.b = 0.8f;
    burst.c = -0.5f;
    EmitBurst(D_001F25C4, D_001F25C8, &burst, 25, burst.spread);
    info = o->info;
    SetFlag(&info->body, 8);
    func_1BF388(D_001F25CC[0], &o->pos, &o->forward, D_001F2640, D_001F2F00);
    PlayPreset(o, func_023530(3));
    n = func_01B7D8(list, 32, &o->pos, 0x129, 0x101, 0x36, 1, radius);
    for (i = 0; i < n; i++) {
        Obj *target = list[i];
        Vec3 dir;
        int result;

        if (target == o->info->root->owner)
            continue;
        if (!target->methods->hit)
            continue;
        if (func_016020(target) && !func_038830(target->info->root, o))
            continue;
        Sub(&dir, &o->pos, &target->pos);
        Normalise(&dir);
        result = Hit(target, 84, &target->pos, &dir, o);
        func_015F48(o->info->root, 13, target, result);
    }
    ClearFlag(&info->body, 8);
}
