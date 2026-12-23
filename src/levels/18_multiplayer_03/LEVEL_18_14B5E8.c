/* RAC5 role
 * Symbol: func_14B5E8
 * Name: AssignInnerRing
 * Kind: descriptive
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Collects up to 12 followers of one target with their distance to
 *   a centre and marks the nearest ones, up to the configured limit, as inner
 *   ones. A follower that is already inner counts as one unit nearer, so
 *   places do not change too often. Then func_14AA98 places the group.
 * Evidence: The candidates are sorted by distance with the comparison
 *   func_14B838, and flag 2 of a slot marks the inner place. Which characters
 *   use this group is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x14B5E8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x14B5E8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Moby;

typedef struct {
    Moby *moby;
    char pad_04[0x14];
    unsigned char flags;
    char pad_19[3];
} Slot;

typedef struct {
    Slot slots[12];
    Moby *(*get_target[12])(Moby *moby);
} Group;

typedef struct {
    char pad_00[0x15];
    unsigned char inner_limit;
} Config;

typedef struct {
    float distance;
    unsigned int slot;
} Candidate;

extern float sqrtf(float value);
extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *left, const void *right));
extern int func_14B838(const void *left, const void *right);
extern void func_14AA98(Group *group, Config *config, Moby *target, Vec3 *center);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return Sqrt(dx * dx + dy * dy + dz * dz);
}

void func_14B5E8(Group *group, Config *config, Moby *target, Vec3 *center)
{
    Candidate candidates[12];
    int count = 0;
    unsigned int limit = config->inner_limit;
    unsigned int i;
    int j;

    for (i = 0; i < 12; i++) {
        Slot *slot = &group->slots[i];

        if ((slot->flags & 1) && group->get_target[i](slot->moby) == target) {
            candidates[count].slot = i;
            candidates[count].distance = Distance(&slot->moby->position, center);
            if (slot->flags & 2)
                candidates[count].distance -= 1.0f;
            count++;
        }
    }
    if (count > limit) {
        unsigned int near;
        unsigned int far;

        qsort(candidates, count, sizeof(Candidate), func_14B838);
        for (near = 0; near < limit; near++)
            group->slots[candidates[near].slot].flags |= 2;
        for (far = limit; far < count; far++)
            group->slots[candidates[far].slot].flags &= ~2;
    } else {
        for (j = 0; j < count; j++)
            group->slots[candidates[j].slot].flags |= 2;
    }
    func_14AA98(group, config, target, center);
}
