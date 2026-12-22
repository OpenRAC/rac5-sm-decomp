/* RAC5 role
 * Symbol: func_1B5DC0
 * Name: UpdateTripleWaveBeacon
 * Kind: descriptive
 * Subsystem: Weapons / Triple wave beacon
 * Confidence: high
 * Behavior: Counts the beacon's lifetime down by one per call and switches
 *   it to its expiring state at zero, or as soon as the attached target is no
 *   longer valid. In the expiring state it fades the alpha down by 17 per call
 *   and then releases the object. While active it follows the target when the
 *   target's class allows it, and every 45 calls it spawns the next of three
 *   waves slightly ahead of its position.
 * Evidence: The body is the update callback of TripleWaveBeacon. func_123F58
 *   concatenates the stored local matrix with the target's matrix, func_1DA670
 *   converts the fade value for the tint alpha, and func_15E990 is called with
 *   modes 1, 2 and 3 in turn. The exact effect of each mode is not described
 *   here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1B5DC0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1B5DC0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags_3C;
} Def;

typedef struct {
    char pad_00[0x10];
    Def *def_10;
} Cls;

typedef struct {
    char pad_00[0x40];
    Cls *cls_40;
    char pad_44[0x20];
    unsigned int flags_64;
} Target;

typedef struct {
    char pad_00[0x1C];
    float cool_1C;
    float fade_20;
    Target *target_24;
    char aim_28[0x30];
    float pose_58[4];
} Node;

typedef struct {
    char pad_00[0x10];
    Vec4 r1_10;
    char spawn_20[0x10];
    Vec4 pos_30;
    char pad_40[5];
    unsigned char state_45;
    char pad_46[0x12];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    unsigned int tint_68;
    char pad_6C[4];
    float hp_70;
} Obj;

extern unsigned int func_1DA670(float f);
extern void func_079CF8(Obj *o, int mode);
extern void func_123F58(Obj *o, float *pose, Target *t);
extern void func_11F8B8(void *dst, void *src);
extern Obj *func_15E990(Vec4 *position, const void *forward, int mode, unsigned int amount);

static __inline__ void Kill(Obj *o)
{
    o->flags_64 |= 0x40;
    o->state_45 = 3;
    o->tint_68 = 0xFFFFFFFF;
}

static __inline__ void AddScaled(Vec4 *d, Vec4 *a, Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

void func_1B5DC0(Obj *o)
{
    Node *n;
    Target *t;
    Vec4 p;
    float f;

    n = o->node_58;
    if (o->state_45 != 3) {
        o->hp_70 = o->hp_70 - 1.0f;
        if (o->hp_70 <= 0.0f) {
            Kill(o);
        }
    } else {
        if (n->fade_20 != 0.0f) {
            f = n->fade_20 - 17.0f;
            n->fade_20 = f;
            if (f < 0.0f) {
                n->fade_20 = 0.0f;
            }
            o->tint_68 = (func_1DA670(n->fade_20) << 24) | (o->tint_68 & 0xFFFFFF);
        } else {
            func_079CF8(o, 1);
            return;
        }
    }
    t = n->target_24;
    if (t != 0) {
        if ((t->flags_64 & 0xF) != 1) {
            o->flags_64 |= 0x40;
            o->tint_68 = 0xFFFFFFFF;
            o->state_45 = 3;
            return;
        }
        if (t->cls_40->def_10->flags_3C & 8) {
            func_123F58(o, n->pose_58, t);
            func_11F8B8(n->aim_28, n->target_24);
        }
    }
    n->cool_1C = n->cool_1C - 1.0f;
    if (!(n->cool_1C <= 0.0f)) {
        return;
    }
    n->cool_1C = 45.0f;
    AddScaled(&p, &o->pos_30, &o->r1_10, 0.20000000298023224f);
    switch (o->state_45) {
    case 0:
        func_15E990(&p, o->spawn_20, 1, 0);
        o->state_45 = 1;
        break;
    case 1:
        func_15E990(&p, o->spawn_20, 2, 0);
        o->state_45 = 2;
        break;
    case 2:
        func_15E990(&p, o->spawn_20, 3, 0);
        o->state_45 = 0;
        break;
    }
}
