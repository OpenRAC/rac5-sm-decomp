/* Local USA REL link with gnu-ee-trial emits 836 of 904 bytes.
 * The first difference is +0x0.
 * Revisit the horizontal probe's temporary layout and cone test.
 */
/* Finds the closest candidate in the forward cone with an unobstructed probe. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x28];
    float height;
    char pad2C[8];
} TargetState;

typedef struct {
    char pad00[4];
    const TargetState *states;
} TargetClass;

typedef struct Target Target;

typedef struct {
    char pad00[0x10];
    Target *candidates[8];
    char pad30[4];
    unsigned char selected;
} CandidateList;

typedef struct Obj0785A0 {
    unsigned char pad00[4];
    float ang04;
    float ang08;
    unsigned char pad0C[0x10];
    unsigned int flags1C;
    unsigned int flags20;
} Obj0785A0;

typedef struct {
    unsigned short index;
    unsigned char pad02, bank;
    char pad04[4];
    Obj0785A0 effect;
} ProbeState;

struct Target {
    char pad00[0x10];
    Vec3 velocity;
    char pad1C[4];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    TargetClass *cls;
    unsigned char mode;
    unsigned char pad45;
    unsigned char inverted;
    char pad47[0xD];
    CandidateList *list;
    ProbeState *probe;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} CollisionEntry;

typedef struct {
    CollisionEntry *entries;
    char pad04[0x64];
} CollisionBank;

typedef struct {
    char pad00[0x10];
    Target *target;
    int type;
    char pad18[8];
} Hit;

extern CollisionBank D_0021C4DC[];
extern float sqrtf(float);
extern int func_01F4E0(float distance, float *hitDistance, Hit *hit,
                       Vec3 *origin, Vec3 *direction, int mask, int, int);
extern void func_071A28(Obj0785A0 *effect, void *position, int kind, int amount);

static __inline__ CollisionEntry *CollisionFor(ProbeState *probe)
{
    return &D_0021C4DC[probe->bank].entries[probe->index];
}

void func_181B30(Target *self)
{
    CandidateList *list = self->list;
    ProbeState *probe = self->probe;
    Target *best = 0;
    unsigned int bestIndex = 0;
    float bestDistance2 = 10000.0f;
    unsigned int i;
    Vec3 origin;

    for (i = 0; i < 8; ++i) {
        Target *candidate = list->candidates[i];
        Vec3 ahead, delta, direction;
        float distance2, distance, scale, dot, hitDistance;
        Hit hit;

        if (candidate == 0 || (candidate->flags & 0x420))
            continue;
        if (self->inverted == 0 ? self->position.y < candidate->position.y :
                                 candidate->position.y < self->position.y)
            continue;

        origin.x = self->position.x;
        origin.y = self->position.y + 1.0f;
        origin.z = self->position.z;
        ahead.x = candidate->position.x + candidate->velocity.x * 0.5f;
        ahead.y = candidate->position.y + candidate->velocity.y * 0.5f;
        ahead.z = candidate->position.z + candidate->velocity.z * 0.5f;
        delta.x = ahead.x - origin.x;
        delta.y = ahead.y - origin.y;
        delta.z = ahead.z - origin.z;
        distance2 = delta.x * delta.x + delta.z * delta.z;
        if (bestDistance2 < distance2)
            continue;

        distance = sqrtf(distance2);
        dot = (delta.x * self->forward.x + delta.z * self->forward.z) / distance;
        if (dot < 0.9816269874572754f)
            continue;

        scale = 1.0f / distance;
        direction.x = scale * delta.x;
        direction.y = scale * delta.y;
        direction.z = scale * delta.z;
        if (probe->index != 0xFFFF)
            CollisionFor(probe)->flags |= 8;
        if (func_01F4E0(distance, &hitDistance, &hit, &origin, &direction, 0x828, 0, 0) == 0) {
            if (probe->index != 0xFFFF)
                CollisionFor(probe)->flags &= ~8;
            best = candidate;
            bestDistance2 = distance2;
            bestIndex = i;
        }
    }

    if (best == 0) {
        list->selected = 0xFF;
    } else {
        float height = best->cls->states[best->mode].height;
        if (self->inverted)
            height = -height;
        list->selected = bestIndex;
        origin.x = best->position.x;
        origin.y = best->position.y + height;
        origin.z = best->position.z;
        func_071A28(&probe->effect, &origin, 2, 1000);
    }
}
