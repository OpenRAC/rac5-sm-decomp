/* RAC5 role
 * Symbol: func_1C6470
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
 * Evidence: func_01CD60 fills the target list, func_0168C0 and func_041458
 *   filter it, and the hit handler is slot 0x20 of the target's method table.
 *   D_002629D8 is the attack damage table; kind 2 halves the damage.
 *   func_0167E8 receives the result. The exact meaning of flag 8 and of the
 *   effect ids is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C6470; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1C6470 */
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

extern int D_00251EDC;
extern int D_00251EE0;
extern int D_00251EE4[1];
extern char D_00251F58[];
extern char D_00252D70[];
extern char D_00271D90[];
/* The attack damage table: 259 entries of 16 bytes (kind, damage, element, hit class). */
extern DamageInfo D_002629D8[];

extern void func_088720(Obj *o, Vec3 *out, int a, int b);
extern void func_0FB378(unsigned int index, Vec3 *pos);
extern void func_225590(int a, int b, Burst *burst, int count, float f0, float f1);
extern void func_217F78(int a, Vec3 *pos, Vec3 *dir, char *p, char *q);
extern SoundPreset *func_024AB8(unsigned int index);
extern void func_088940(Obj *o, SoundPreset *sound, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern unsigned int func_01CD60(Obj **list, int max, Vec3 *pos, int a, int b, int c, int d, float radius);
extern int func_0168C0(Obj *o);
extern int func_041458(Root *root, Obj *o);
extern int func_0167E8(Root *root, int wanted, Obj *o, int result);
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
    func_225590(a, b, burst, count, spread, spread);
}

static __inline__ void PlayPreset(Obj *o, SoundPreset *sound)
{
    if (sound)
        func_088940(o, sound, 0, 0, 0, 0, 0, 1,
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
    e = &D_002629D8[index];
    return target->methods->hit(target, e->element, e->hitClass, pos, dir, source, GetDamage(e));
}

void func_1C6470(Obj *o, float radius)
{
    Vec3 at;
    Burst burst;
    Obj *list[32];
    Info *info;
    unsigned int n;
    unsigned int i;

    func_088720(o, &at, 0, 0);
    func_0FB378(7, &at);
    burst.spread = 0.0f;
    Copy(&burst.pos, &at);
    burst.d = D_00271D90;
    burst.a = 0.5f;
    burst.b = 0.8f;
    burst.c = -0.5f;
    EmitBurst(D_00251EDC, D_00251EE0, &burst, 25, burst.spread);
    info = o->info;
    SetFlag(&info->body, 8);
    func_217F78(D_00251EE4[0], &o->pos, &o->forward, D_00251F58, D_00252D70);
    PlayPreset(o, func_024AB8(3));
    n = func_01CD60(list, 32, &o->pos, 0x129, 0x101, 0x36, 1, radius);
    for (i = 0; i < n; i++) {
        Obj *target = list[i];
        Vec3 dir;
        int result;

        if (target == o->info->root->owner)
            continue;
        if (!target->methods->hit)
            continue;
        if (func_0168C0(target) && !func_041458(target->info->root, o))
            continue;
        Sub(&dir, &o->pos, &target->pos);
        Normalise(&dir);
        result = Hit(target, 84, &target->pos, &dir, o);
        func_0167E8(o->info->root, 13, target, result);
    }
    ClearFlag(&info->body, 8);
}
