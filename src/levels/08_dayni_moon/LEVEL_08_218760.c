/* RAC5 role
 * Symbol: func_218760
 * Name: DamageObjectsInRadius
 * Kind: descriptive
 * Subsystem: Combat / Area damage
 * Confidence: high
 * Behavior: Collects up to 32 objects around the position within the given
 *   radius and, for each object whose class has a hit method, computes the
 *   normalized direction from the object to the position. It calls the hit
 *   method with entry 0xF2 of the damage table, using half the damage when the
 *   entry kind is 2. When the method returns 2 it registers a 120 unit effect
 *   on the object with func_07C020.
 * Evidence: D_002629D8 is the 16-byte damage table (kind, damage, element,
 *   hit class) used by other damage functions, func_01CD60 fills the object
 *   list, and func_07C020 adds a timed entry for the object. The meaning of
 *   result 2 and of the unused strength parameter is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x218760; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x218760 */
typedef struct Obj Obj;

typedef struct Methods {
    char pad00[0x20];
    int (*hit)(Obj *self, int kind, int flags, const float *pos, const float *dir, int source, float damage);
} Methods;

struct Obj {
    char pad00[0x30];
    float pos[3];
    char pad3C[4];
    Methods *methods;
};

typedef struct DamageInfo {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

typedef struct Hero {
    char pad000[0x59C];
    int source;
} Hero;

extern DamageInfo D_002629D8[];
extern Hero D_002843D0;

extern float sqrtf(float x);
extern unsigned int func_01CD60(Obj **out, int max, float *pos, int a, int b, int c, int d, float radius);
extern void func_07C020(int a, Obj *obj, int c, int d, float h);

static __inline__ void Direction(float *out, const float *a, const float *b)
{
    float len;
    float inv;

    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
    len = out[0] * out[0] + out[1] * out[1] + out[2] * out[2];
    if (!(len < 2.3841858e-07f)) {
        inv = 1.0f / sqrtf(len);
        out[0] = out[0] * inv;
        out[1] = out[1] * inv;
        out[2] = out[2] * inv;
    }
}

static __inline__ float DamageAmount(const DamageInfo *d)
{
    switch (d->kind) {
    case 0:
    case 1:
        return d->damage;
    case 2:
        return d->damage * 0.5f;
    default:
        return d->damage;
    }
}

static __inline__ int Hit(Obj *o, int index, const float *pos, const float *dir, int source)
{
    const DamageInfo *d;

    if (o->methods->hit == 0)
        return -1;
    d = &D_002629D8[index];
    return o->methods->hit(o, d->element, d->hitClass, pos, dir, source, DamageAmount(d));
}

void func_218760(float *pos, float radius, float strength)
{
    Obj *list[32];
    float dir[3];
    unsigned int count;
    unsigned int i;

    count = func_01CD60(list, 32, pos, 0x129, 0x101, 2, 1, radius);
    for (i = 0; i < count; i++) {
        Obj *o = list[i];

        if (o->methods == 0 || o->methods->hit == 0)
            continue;
        Direction(dir, pos, o->pos);
        if (Hit(o, 0xF2, o->pos, dir, D_002843D0.source) == 2)
            func_07C020((int)&D_002843D0, o, 0xF3, 0, 120.0f);
    }
}
