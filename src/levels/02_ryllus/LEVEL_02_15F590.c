/* RAC5 role
 * Symbol: func_15F590
 * Name: AcquireTargetNearPoint
 * Kind: descriptive
 * Subsystem: Actors / Targeting
 * Confidence: medium
 * Behavior: Searches for a target within 15 units of a fixed object position
 *   plus an offset. When one is found and its own method accepts, it is stored
 *   in the caller's link and given to the mover of the owner, and the mover is
 *   sent to a point that lies 0.75 units short of the target on the line from
 *   the player object; otherwise the link is cleared.
 * Evidence: func_0011D8 is the accepted accessor of the current player
 *   object, with D_0022CD40 as fallback; func_07EE88 is the accepted mover
 *   target setter. The height added to the direction comes from the row of the
 *   target's table selected by its byte 0x44. The class of the fixed object
 *   D_0024C650 is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15F590; one complete USA placement
 */

/* LEVEL_02.REL:0x15F590 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Target Target;

typedef struct {
    char pad_00[8];
    int (*accepts_08)(Target *t);
} Methods;

typedef struct {
    char pad_00[0x28];
    float height_28;
    char pad_2C[8];
} Row;

typedef struct {
    char pad_00[4];
    Row *rows_04;
    char pad_08[0x34];
    unsigned char count_3C;
} Table;

struct Target {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[4];
    Table *table_40;
    unsigned char row_44;
    char pad_45[0x13];
    Methods **methods_58;
};

typedef struct {
    char pad_00[4];
    Target *target_04;
} Link;

typedef struct {
    char pad_00[0xCC];
    char mover_CC[4];
} Owner;

typedef struct {
    char pad_00[0x54];
    Link *link_54;
    Owner *owner_58;
} Source;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Actor;

extern Actor D_0024C650;
extern Vec3 D_00233068;
extern Actor D_0022CD40;

extern Target *func_15F298(Source *s, float *org, void *buf, float r);
extern void func_07EC18(void *o, int a, Target *t, int b);
extern void func_07EE88(void *o, float *p, int a, int b);
extern Actor *func_0011D8(void);
extern float sqrtf(float x);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (squared < 2.384185791015625e-07f) {
        return;
    }
    scale = length / sqrtf(squared);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void func_15F590(Source *s)
{
    Link *link = s->link_54;
    Owner *owner = s->owner_58;
    Actor *center = &D_0024C650;
    Vec3 origin;
    char buf[0x10];
    Vec3 offset;
    Vec3 goal;
    Target *target;
    Actor *actor;

    Add(&origin, &center->pos_30, &D_00233068);
    target = func_15F298(s, &origin.x, buf, 15.0f);
    if (target != 0 && (*target->methods_58)->accepts_08(target)) {
        link->target_04 = target;
        func_07EC18(owner->mover_CC, 1, target, 1);
        actor = func_0011D8() ? func_0011D8() : &D_0022CD40;
        Sub(&offset, &target->pos_30, &actor->pos_30);
        if (target->table_40->count_3C) {
            offset.y += target->table_40->rows_04[target->row_44].height_28;
        }
        SetLength(&offset, Length(&offset) - 0.75f);
        Add(&goal, &actor->pos_30, &offset);
        func_07EE88(owner->mover_CC, &goal.x, 2, 0);
    } else {
        link->target_04 = 0;
    }
}
