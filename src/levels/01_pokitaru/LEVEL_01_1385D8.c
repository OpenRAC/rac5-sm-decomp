/* RAC5 role
 * Symbol: func_1385D8
 * Name: AttachSeekerToTarget
 * Kind: inferred
 * Subsystem: Weapons / Attached effect
 * Confidence: medium
 * Behavior: Tries to attach an effect object from a source to a target. It
 *   returns 0 when the target is missing, carries flag 8, takes no damage, is
 *   one of five excluded classes or stands on no ground within 0.2. If one of
 *   the existing effect objects already belongs to the target, it only changes
 *   that object's source when the old source is gone or the new one has at
 *   least the same value, and returns 0. Otherwise it creates the object of
 *   class 0x355E8368, stores target, source and offset, scales it for the
 *   target's class, sends the target the damage entry 19 and returns 1.
 * Evidence: The accepted per-frame check of the same objects at 0x138990
 *   reads the same state fields and uses entry 19 of the damage table
 *   D_00218D58. func_07C558 is the spawn call used with registry entries;
 *   func_1366E0 returns a float of an object's state whose meaning is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1385D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1385D8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x28];
    float scale;
    char pad2C[8];
} Rec;

typedef struct {
    int f00;
    Rec *recs;
    char pad08[0x18];
    int (*damage)(Obj *self, int element, int hitClass, Vec3 *pos, Vec3 *dir, Obj *source, float amount);
    unsigned int id;
} Class;

typedef struct {
    int owner;
    Obj *target;
    Obj *source;
    Vec3 offset;
    int f18;
} State;

struct Obj {
    char pad00[0x10];
    Vec3 up;
    char pad1C[0x14];
    Vec3 pos;
    char pad3C[4];
    Class *class;
    unsigned char idx;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
    int f68;
    char pad6C[0x14];
};

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

extern Registry *D_00206D90;
extern Obj *D_002070EC;
extern Obj *D_002070F0;
extern DamageInfo D_00218D58[];

extern long func_0140B0(Vec3 *pos, float *outY, int checkFlags, int mask, int value, float height);
extern float func_1366E0(void *obj);
extern Obj *func_07C558(Entry *entry, unsigned int id, Obj *parent, int slot);

static inline Entry *FindEntry(unsigned int id)
{
    Registry *registry = D_00206D90;
    unsigned int i;

    for (i = 0; i < registry->count; i++) {
        if (registry->entries[i].id == id)
            return &registry->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int id, Obj *parent)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_07C558(entry, id, parent, 0xFF);
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static inline int Damage(Obj *target, int kind, Vec3 *pos, Vec3 *dir, Obj *source)
{
    DamageInfo *info;

    if (target->class->damage == 0)
        return -1;
    info = &D_00218D58[kind];
    return target->class->damage(target, info->element, info->hitClass, pos, dir, source, DamageOf(info));
}

int func_1385D8(Obj *target, Obj *source, int param)
{
    Obj *it;
    Obj *obj;
    State *state;

    if (target == 0 || (target->flags & 8) || target->class->damage == 0
        || target->class->id == 0x6DE6BC38 || target->class->id == 0xB132D54A || target->class->id == 0x131380AC
        || target->class->id == 0xB9CDB17C || target->class->id == 0xEB86864B)
        return 0;
    if (!func_0140B0(&target->pos, 0, 1, 0x38, 0, 0.2f))
        return 0;
    for (it = D_002070EC; it != D_002070F0; it++) {
        State *other = it->state;

        if (other->target == target) {
            if (other->source == 0 || (other->source->flags & 0xF) != 1
                || func_1366E0(source) >= func_1366E0(other->source)) {
                other->source = source;
                return 0;
            }
        }
    }
    obj = Create(0x355E8368, target);
    if (obj == 0)
        return 0;
    state = obj->state;
    state->owner = source->state->owner;
    state->target = target;
    state->source = source;
    obj->f68 = param;
    obj->flags |= 0x80;
    Scale(&obj->up, target->class->recs[target->idx].scale);
    Sub(&state->offset, &obj->pos, &target->pos);
    state->f18 = 0;
    Damage(state->target, 19, &obj->pos, &state->offset, obj);
    return 1;
}
