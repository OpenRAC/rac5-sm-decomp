/* RAC5 role
 * Symbol: func_1BF658
 * Name: UpdateGuardingActor
 * Kind: inferred
 * Subsystem: Enemy / Behavior state
 * Confidence: medium
 * Behavior: Updates one state of an actor each frame. It requests state 11
 *   when the player is near and inside the region, state 5 when health is zero
 *   or the movement helper does not return 1, and state 8 when the current
 *   path node is marked. Otherwise it registers the bounds of the linked owner
 *   again in its collision pool and keeps animation 16 playing.
 * Evidence: func_1C0DD0 tests a distance of 30 units and a trigger volume,
 *   func_083710 returns the current animation index and func_0835F8 starts an
 *   animation. func_09BF28 removes the old pool entry before func_09B940 adds
 *   the new one. The meaning of the state numbers is inferred only from their
 *   conditions.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BF658; one complete USA placement
 */

/* LEVEL_02.REL:0x1BF658 */
typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int w_0C;
    int w_10;
    int w_14;
    char pad_18[0x1C];
} Ent;

typedef struct {
    char pad_00[4];
    Ent *ents_04;
    char pad_08[0x37];
    unsigned char b_3F;
} Model;

typedef struct {
    char pad_00[0x19];
    unsigned char b_19;
    char pad_1A[2];
} Node;

typedef struct {
    char pad_00[0x58];
    Node *nodes_58;
} Path;

typedef struct {
    char pad_00[0x34];
    Path *path_34;
} Cfg;

typedef struct {
    unsigned short handle_00;
    char pad_02;
    unsigned char pool_03;
    Obj *owner_04;
    Vec3 low_08;
    Vec3 high_14;
    unsigned char nextPool_20;
    char pad_21;
    unsigned short flags_22;
} Slot;

typedef struct {
    char pad_00[0x44];
    Slot slot_44;
    char pad_68[0x28];
    unsigned char node_90;
} Rec;

struct Obj {
    char pad_00[0x30];
    Vec3 pos_30;
    float w_3C;
    Model *model_40;
    unsigned char ent_44;
    unsigned char state_45;
    char pad_46[0xE];
    Cfg *cfg_54;
    Rec *rec_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float health_70;
};

typedef struct {
    char pad[0x68];
} Pool;

extern float D_002227C0;
extern float D_0023E618[];
extern Pool D_00246BF8[];
extern int func_1C0DD0(Obj *o);
extern void func_1BEE60(Obj *o, unsigned char state, unsigned char next);
extern void func_030820(float, Cfg *out, Obj *actor, float *other, unsigned long flags);
extern void func_09BF28(Pool *pool, unsigned int index);
extern void func_09B940(Pool *pool, Slot *slot, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_083710(Obj *o);
extern void func_0835F8(Obj *o, unsigned int idx, float x, int a, int b, float y);

static __inline__ void Copy4(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __inline__ Vec3 *Add3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
    return d;
}

static __inline__ void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09BF28(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_1BF658(Obj *o)
{
    Cfg *cfg;
    Rec *rec;
    Slot *slot;
    Obj *owner;
    Ent *ent;
    unsigned int flags;
    unsigned int alt;
    unsigned int base;
    unsigned int all;
    unsigned int nextPool;
    Vec3 *lowCorner;
    int res;
    float position[4];
    Vec3 low;
    Vec3 high;

    cfg = o->cfg_54;
    rec = o->rec_58;
    if (func_1C0DD0(o) != 0) {
        func_1BEE60(o, o->state_45, 11);
        return;
    }
    if (o->health_70 <= 0.0f) {
        func_1BEE60(o, o->state_45, 5);
        return;
    }
    if (cfg->path_34 != 0) {
        Node *node = &cfg->path_34->nodes_58[rec->node_90];

        if (node->b_19 == 1) {
            func_1BEE60(o, o->state_45, 8);
            return;
        }
    }
    slot = &rec->slot_44;
    Copy4(position, &o->pos_30.x);
    res = ((int (*)(float amount, Cfg *out, Obj *actor, float *other, unsigned long flags))func_030820)(D_002227C0, cfg, o, D_0023E618, 0);
    owner = slot->owner_04;
    lowCorner = Add3(&low, &slot->low_08, &owner->pos_30);
    Add3(&high, &slot->high_14, &owner->pos_30);
    ent = &owner->model_40->ents_04[owner->ent_44];
    base = owner->flags_64 & 0x1420;
    alt = base | 1;
    flags = base | 0x81;
    if (ent->w_0C == 0) {
        flags = alt;
    }
    if (ent->w_10 != 0) {
        flags |= 0x100;
    }
    if (ent->w_14 != 0) {
        flags |= 0x200;
    }
    if (owner->model_40->b_3F == 1) {
        flags |= 0x800;
    }
    if ((owner->flags_64 >> 3) & 1) {
        flags |= 0x400;
    }
    all = flags | slot->flags_22;
    nextPool = slot->nextPool_20;
    Release(&D_00246BF8[slot->pool_03], &slot->handle_00);
    slot->pool_03 = nextPool;
    func_09B940(&D_00246BF8[nextPool], slot, lowCorner, &high, all);
    if (res != 1) {
        func_1BEE60(o, o->state_45, 5);
    } else if (func_083710(o) != 16) {
        func_0835F8(o, 16, 0.15f, 0, 1, 0.0f);
    }
}
