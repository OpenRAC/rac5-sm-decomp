/* Pick the closest eligible navigation entry in a horizontal direction cone.
 *
 * The qualified divide-padding route emits 880 bytes with 184 differing words
 * in both USA placements. The first difference is +0x00. Reopen by tracing
 * the preferred entry's delta spill and nearest-pointer lifetime before sqrtf.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x40];
    unsigned int flags;
} Attributes;

typedef struct {
    char pad00[0x10];
    Attributes *attributes;
} ActorClass;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    ActorClass *cls;
} Actor;

typedef struct {
    Actor *actor;
    int pad04;
} Entry;

typedef struct {
    Entry entries[8];
    Entry *preferred;
    unsigned char count;
} Navigation;

typedef struct {
    char pad00[0x58];
    Navigation *nav;
} Owner;

extern float sqrtf(float);

static __inline__ float ClampDot(float dot)
{
    const float low = -1.0f;
    const float high = 1.0f;
    const float *bound;

    bound = dot < low ? &low : high < dot ? &high : &dot;
    return *bound;
}

Entry *func_1D5470(Owner *owner, Actor *self, const Vec3 *origin, float *distance,
                   float minimum2, float maximum2, float minDot, float maxDot,
                   const Actor *skip)
{
    Navigation *nav = owner->nav;
    Entry *preferred = nav->preferred;
    Entry *nearest = 0;
    Actor *preferredActor = 0;
    float nearestDistance = 1.0e30f;
    unsigned char i;
    float delta[2];

    if (preferred != 0) {
        preferredActor = preferred->actor;
        if (preferredActor != self && preferredActor != skip) {
            float d2;

            delta[0] = preferredActor->position.x - origin->x;
            delta[1] = preferredActor->position.z - origin->z;
            d2 = delta[0] * delta[0] + delta[1] * delta[1];
            if (d2 <= maximum2) {
                float length = sqrtf(d2);
                float dot = ClampDot((delta[0] * self->forward.x + delta[1] * self->forward.z) / length);
                if (minDot <= dot && dot <= maxDot) {
                    if (distance != 0)
                        *distance = length;
                    return preferred;
                }
            }
        }
    }

    for (i = 0; i < nav->count; ++i) {
        Entry *entry = &nav->entries[i];
        Actor *actor = entry->actor;
        float d2, length, dot;

        if (actor == self || (actor->cls->attributes->flags & 4)
            || actor == skip || actor == preferredActor)
            continue;

        delta[0] = actor->position.x - origin->x;
        delta[1] = actor->position.z - origin->z;
        d2 = delta[0] * delta[0] + delta[1] * delta[1];
        if (d2 <= minimum2 || maximum2 < d2)
            continue;

        length = sqrtf(d2);
        dot = ClampDot((delta[0] * self->forward.x + delta[1] * self->forward.z) / length);
        if (minDot <= dot && dot <= maxDot) {
            nearest = entry;
            nearestDistance = length;
            maximum2 = d2;
        }
    }
    if (nearest != 0 && distance != 0)
        *distance = nearestDistance;
    return nearest;
}
