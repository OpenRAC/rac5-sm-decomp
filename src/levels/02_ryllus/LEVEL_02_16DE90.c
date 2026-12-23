/* RAC5 role
 * Symbol: func_16DE90
 * Name: SelectAttackers
 * Kind: descriptive
 * Subsystem: Enemies / Group positions
 * Confidence: high
 * Behavior: Chooses which members of a group may attack. It lists the active
 *   slots of the group with their distance to a point, one unit less for those
 *   already chosen, and clears flag 8 of each. When the group is larger than
 *   the limit of the manager, it sorts the list, sets flag 2 for the nearest
 *   members up to the limit and clears it for the rest. Otherwise it sets flag
 *   2 for all. Then it lets func_16D3F0 place the group.
 * Evidence: func_16E100 compares two entries by distance. func_16D3F0 is the
 *   accepted routine that splits the same slots by flag 2 into an inner and an
 *   outer circle. The limit is the byte at 0x109 and the member count of each
 *   group follows it. The class of the enemies is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16DE90; one complete USA placement
 */

/* LEVEL_02.REL:0x16DE90 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Object {
    char pad_00[0x30];
    Vec3 pos;
} Object;

typedef struct Slot {
    Object *object;
    char pad_04[0x14];
    unsigned char flags;
    char pad_19[2];
    unsigned char group;
} Slot;

typedef struct Squad {
    Slot slots[8];
    char pad_E0[0x29];
    unsigned char limit;
    unsigned char counts[2];
} Squad;

typedef struct Rank {
    float distance;
    int slot;
} Rank;

extern float sqrtf(float x);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern int func_16E100(const void *a, const void *b);
extern void func_16D3F0(Squad *squad, int group, const Vec3 *pos);

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    float d = x * x + y * y + z * z;

    return sqrtf(d);
}

void func_16DE90(Squad *squad, int group, const Vec3 *pos)
{
    Rank ranks[8];
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        Slot *slot = &squad->slots[i];

        if ((slot->flags & 1) && slot->group == group) {
            ranks[count].slot = i;
            ranks[count].distance = Distance(&slot->object->pos, pos);
            if (slot->flags & 2)
                ranks[count].distance -= 1.0f;
            slot->flags &= ~8;
            count++;
        }
    }
    if (squad->limit < squad->counts[group]) {
        unsigned int j;
        unsigned int k;

        qsort(ranks, count, sizeof(Rank), func_16E100);
        for (j = 0; j < squad->limit; j++)
            squad->slots[ranks[j].slot].flags |= 2;
        for (k = squad->limit; k < squad->counts[group]; k++)
            squad->slots[ranks[k].slot].flags &= ~2;
    } else {
        int j;

        for (j = 0; j < squad->counts[group]; j++)
            squad->slots[ranks[j].slot].flags |= 2;
    }
    func_16D3F0(squad, group, pos);
}
