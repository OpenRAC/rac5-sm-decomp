/* RAC5 role
 * Symbol: func_1555C8
 * Name: HitTargetAhead
 * Kind: descriptive
 * Subsystem: Enemy / Melee hit
 * Confidence: medium
 * Behavior: Checks the target kept in the state of the object. When its
 *   height differs by at most 1.5 and it lies within 0.75 units, seen from
 *   above, of the point one unit ahead of the object, the target's hit method
 *   is called with that point, the direction of the object, the object itself
 *   and an amount from the tuning table of the current level. Returns 1 after
 *   a hit and 0 otherwise.
 * Evidence: The method at 0x20 of the class record gets target, element,
 *   class, position, direction, source and amount, the same order as in
 *   LEVEL_01:0x174298. The row of D_001CFED0 is chosen by D_001D16A0 minus 16,
 *   which fits the multiplayer level numbers. That column 1 is the damage of
 *   this attack is read from its place in the call.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1555C8; one complete USA placement
 */

/* LEVEL_19.REL:0x1555C8 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct Object Object;

typedef struct {
    char pad0[0x20];
    int (*hit)(Object *target, int element, int hit_class, Vec4 *position, Vec4 *direction, Object *source, float amount);
} Class;

typedef struct {
    char pad0[0x40];
    Object *target;
} State;

struct Object {
    char pad0[0x20];
    Vec4 forward;
    Vec4 pos;
    Class *type;
    char pad44[0x14];
    State *state;
};

typedef struct {
    int head[4];
    float values[8][8];
} Table;

extern int D_001D16A0;
extern Table D_001CFED0;

static __inline__ float GetTuning(int column)
{
    return D_001CFED0.values[D_001D16A0 - 16][column];
}

static __inline__ void AddFlat(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->z = a->z + b->z;
}

static __inline__ void SubFlat(Vec2 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

int func_1555C8(Object *o)
{
    State *state = o->state;
    const Vec4 *target = &state->target->pos;
    Vec4 point;
    Vec2 delta;

    if (__builtin_fabsf(o->pos.y - target->y) <= 1.5f) {
        AddFlat(&point, &o->pos, &o->forward);
        SubFlat(&delta, &point, target);
        if (delta.x * delta.x + delta.z * delta.z <= 0.5625f) {
            point.y = o->pos.y;
            point.w = 0.0f;
            state->target->type->hit(state->target, 2, 2, &point, &o->forward, o, GetTuning(1));
            return 1;
        }
    }
    return 0;
}
