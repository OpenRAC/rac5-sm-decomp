/* RAC5 role
 * Symbol: func_1D5470
 * Name: SelectTargetInFront
 * Kind: descriptive
 * Subsystem: AI / Targeting
 * Confidence: high
 * Behavior: Chooses a target for an entity from the owner's list of up to
 *   eight. The current target is returned at once when it is not the entity
 *   itself or the ignored one, lies within the maximum distance, and the
 *   cosine of the angle to the entity's facing is in the given range.
 *   Otherwise every other entity without flag 4 that lies between the minimum
 *   and maximum distance and in the cosine range is considered, and the
 *   nearest slot is returned, or 0. The distance of the result is stored when
 *   the caller asks for it.
 * Evidence: All distances are taken in the horizontal plane from the
 *   position argument and divided into the dot product with the facing at
 *   offset 0x20 of the entity. LEVEL_04 0x176F08 calls it several times with
 *   different cosine ranges such as 0.866 to 1. The meaning of flag 4 of the
 *   class traits is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D5470, LEVEL_08.REL + 0x1FA3F0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x1D5470 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    char pad00[0x40];
    unsigned int flags;
} Traits;

typedef struct {
    char pad00[0x10];
    Traits *traits;
} EntityClass;

typedef struct {
    char pad00[0x20];
    Vec3 facing;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    EntityClass *cls;
} Entity;

typedef struct {
    Entity *entity;
    int data;
} Slot;

typedef struct {
    Slot slots[8];
    Slot *current;
    unsigned char count;
} TargetList;

typedef struct {
    char pad00[0x58];
    TargetList *targets;
} Owner;

extern float sqrtf(float x);

static __inline__ float *ClampRef(float *v, float *lo, float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

/* Clamps by reference: the three operands are temporaries of the calling statement. */
#define CLAMP(v, lo, hi) ({ float v_ = (v), lo_ = (lo), hi_ = (hi); *ClampRef(&v_, &lo_, &hi_); })

static __inline__ float Dot(Vec2 *a, Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

Slot *func_1D5470(Owner *owner, Entity *self, Vec3 *pos, float *distance, Entity *ignored, float min_squared, float max_squared, float min_cos, float max_cos)
{
    TargetList *list = owner->targets;
    Slot *current = list->current;
    Entity *held = 0;
    Slot *best = 0;
    float best_distance = 1.0e30f;
    unsigned char i;

    if (current != 0) {
        held = current->entity;
        if (held != self && held != ignored) {
            Vec2 to;
            float squared;
            float length;
            float angle;

            to.x = held->pos.x - pos->x;
            to.z = held->pos.z - pos->z;
            squared = to.x * to.x + to.z * to.z;
            if (squared <= max_squared) {
                length = sqrtf(squared);
                angle = CLAMP(Dot(&to, &self->facing) / length, -1.0f, 1.0f);
                if (min_cos <= angle && angle <= max_cos) {
                    if (distance != 0)
                        *distance = length;
                    return current;
                }
            }
        }
    }
    for (i = 0; i < list->count; i++) {
        Slot *slot = &list->slots[i];
        Entity *entity = slot->entity;
        Vec2 to;
        float squared;
        float length;
        float angle;

        if (entity == self)
            continue;
        if (entity->cls->traits->flags & 4)
            continue;
        if (entity == ignored || entity == held)
            continue;
        to.x = entity->pos.x - pos->x;
        to.z = entity->pos.z - pos->z;
        squared = to.x * to.x + to.z * to.z;
        if (squared <= min_squared || max_squared < squared)
            continue;
        length = sqrtf(squared);
        angle = CLAMP(Dot(&to, &self->facing) / length, -1.0f, 1.0f);
        if (min_cos <= angle && angle <= max_cos) {
            best = slot;
            best_distance = length;
            max_squared = squared;
        }
    }
    if (best != 0 && distance != 0)
        *distance = best_distance;
    return best;
}
