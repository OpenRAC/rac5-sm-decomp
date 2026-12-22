/* RAC5 role
 * Symbol: func_16E7D0
 * Name: PickNearestLockTarget
 * Kind: descriptive
 * Subsystem: Multiplayer / Target selection
 * Confidence: high
 * Behavior: Walks the lists of the two entries of D_002E5868 and keeps the
 *   nearest usable object in front of the player. An object needs flag 1
 *   without the bits 0x406, a horizontal distance between 0.01 and 8 units and
 *   a direction within about 25 degrees of the player facing. Its aim point is
 *   its position or a local offset of the entry moved by func_102DB8. A line
 *   from the owner to a point 0.3 along the first object axis must be free
 *   according to func_0F0D18. The winner is stored in the owner state and
 *   func_068D70 aims at its point; without one the target is cleared and the
 *   byte at 0x14D is set.
 * Evidence: The accepted setup of D_002E5868 clears two 16-byte entries and
 *   func_0F94B0 builds a segment from two points. The limits 64, 0.0001 and
 *   0.9063 apply to squared distance and cosine, and the part height at 0x28
 *   of a 0x34-byte part is used when the entry has no offset. That a negative
 *   result of func_0F0D18 means no hit is inferred from the use here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x16E7D0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x16E7D0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Part {
    char pad00[0x28];
    float height;
    char pad2C[8];
} Part;

typedef struct Shape {
    char pad00[4];
    Part *parts;
} Shape;

typedef struct Owner {
    char pad00[0xF4];
    int jointCount;
} Owner;

typedef struct Target Target;

typedef struct State {
    Owner *owner;
    char pad04[8];
    Target *target;
    char aim[0x13D];
    char lost;
} State;

struct Target {
    char pad00[0x10];
    Vec3 up;
    char pad1C[4];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Shape *shape;
    unsigned char part;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
};

typedef struct ObjectList {
    char pad00[0xC];
    Target *objects;
    char pad10[0x20];
    int count;
} ObjectList;

typedef struct TargetSource {
    char pad00[8];
    ObjectList *list;
    const Vec3 *offset;
} TargetSource;

typedef struct Segment {
    float data[12];
} Segment;

extern TargetSource D_002E5868[2];

extern float sqrtf(float x);
extern void func_068D70(void *o, void *pos, int idx, int a3);
extern void func_102DB8(Vec3 *dst, const void *mat, const Vec3 *v);
extern void func_0F94B0(const Vec3 *a, const Vec3 *b, Segment *out);
extern int func_0F0D18(Segment *segment, int mode);

static __inline__ void Copy3(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Sub3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled3(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ float DotFlat(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float CosineOf(float dot, float a, float b)
{
    float x = sqrtf(a);
    float y = sqrtf(b);

    return dot / (x * y);
}

void func_16E7D0(Target *o, Target *player)
{
    Vec3 bestPoint;
    Vec3 point;
    State *state = o->state;
    Target *best = 0;
    TargetSource *bestSource = 0;
    float bestDistance = 0.0f;
    TargetSource *source;
    unsigned int i;

    for (i = 0; i < 2 && (source = &D_002E5868[i])->list != 0; i++) {
        Target *end = source->list->objects + source->list->count;
        Target *t = source->list->objects;

        for (; t != end; t++) {
            Vec3 delta;
            Segment segment;
            Vec3 center;
            float along;
            float distance;
            float lengthSq;

            if ((t->flags & 0x407) != 1)
                continue;
            if (source->offset)
                func_102DB8(&point, t, source->offset);
            else
                Copy3(&point, &t->pos);
            Sub3(&delta, &t->pos, &player->pos);
            along = player->forward.x * delta.x + player->forward.z * delta.z;
            if (along < 0.0f)
                continue;
            distance = DotFlat(&delta, &delta);
            if (distance < 0.0001f || distance > 64.0f)
                continue;
            lengthSq = DotFlat(&player->forward, &player->forward);
            if (lengthSq < 0.0001f)
                continue;
            if (CosineOf(along, distance, lengthSq) < 0.9063f)
                continue;
            if (best != 0 && !(distance < bestDistance))
                continue;
            AddScaled3(&center, &point, &t->up, 0.3f);
            func_0F94B0(&o->pos, &center, &segment);
            if (func_0F0D18(&segment, 0) < 0) {
                bestDistance = distance;
                best = t;
                bestSource = source;
                Copy3(&bestPoint, &point);
            }
        }
    }
    if (best) {
        if (bestSource->offset) {
            func_068D70(state->aim, &bestPoint, state->owner->jointCount - 1, 256000);
        } else {
            AddScaled3(&point, &best->pos, &best->up, best->shape->parts[best->part].height);
            func_068D70(state->aim, &point, state->owner->jointCount - 1, 256000);
        }
        state->target = best;
    } else {
        state->target = 0;
        state->lost = 1;
    }
}
