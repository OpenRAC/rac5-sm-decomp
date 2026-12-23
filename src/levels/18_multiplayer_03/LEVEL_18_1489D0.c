/* RAC5 role
 * Symbol: func_1489D0
 * Name: ChooseInnerGroupMembers
 * Kind: descriptive
 * Subsystem: AI / Group positions
 * Confidence: high
 * Behavior: Ranks the active slots of a group by the distance of their
 *   actors to a center point, with one unit less for slots that already belong
 *   to the inner circle. When the group has more members than the inner circle
 *   may hold, it sorts the ranks, sets flag 2 on the nearest ones and clears
 *   it on the others; otherwise it sets flag 2 on every member. It then places
 *   the group with func_147E80. Returns nothing.
 * Evidence: func_147E80 is the accepted placement routine that splits the
 *   slots by flag 2 into an inner and an outer circle. LEVEL_01:0x16F3D0 calls
 *   this function with the player position as center.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1489D0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1489D0 */
typedef struct {
    char pad_00[0x30];
    float position[3];
} Actor;

typedef struct {
    Actor *actor;
    char pad_04[0x14];
    unsigned char flags;
    char pad_19[0x03];
} Slot;

typedef struct {
    Slot slots[12];
    char pad_150[0x08];
    unsigned char count;
} Group;

typedef struct {
    char pad_00[0x15];
    unsigned char inner_count;
} Params;

typedef struct {
    float key;
    int index;
} Rank;

extern float sqrtf(float x);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern int func_148C08(const void *a, const void *b);
extern void func_147E80(Group *group, Params *params, float *center);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Distance(const float *a, const float *b)
{
    float x = a[0] - b[0];
    float y = a[1] - b[1];
    float z = a[2] - b[2];

    return Sqrt(x * x + y * y + z * z);
}

void func_1489D0(Group *group, Params *params, float *center)
{
    Rank ranks[12];
    unsigned int inner_count = params->inner_count;
    unsigned int count = 0;
    unsigned int i;
    Slot *slot = group->slots;

    for (i = 0; i < 12; i++) {
        if (slot[i].flags & 1) {
            ranks[count].index = i;
            ranks[count].key = Distance(slot[i].actor->position, center);
            if (slot[i].flags & 2) {
                ranks[count].key -= 1.0f;
            }
            count++;
        }
    }
    if (inner_count < group->count) {
        unsigned int j;
        unsigned int k;

        qsort(ranks, count, sizeof(Rank), func_148C08);
        for (j = 0; j < inner_count; j++) {
            group->slots[ranks[j].index].flags |= 2;
        }
        for (k = inner_count; k < group->count; k++) {
            group->slots[ranks[k].index].flags &= ~2;
        }
    } else {
        int j;

        for (j = 0; j < group->count; j++) {
            group->slots[ranks[j].index].flags |= 2;
        }
    }
    func_147E80(group, params, center);
}
