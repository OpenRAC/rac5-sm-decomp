/* RAC5 role
 * Symbol: func_1686F0
 * Name: ChooseInnerRingMembers
 * Kind: descriptive
 * Subsystem: Artificial intelligence / Squad placement
 * Confidence: high
 * Behavior: Decides which members of a squad stand on the inner ring. It
 *   collects the active members with their distance to the center, one unit
 *   shorter for members already on the inner ring. When there are more members
 *   than inner places it sorts them and gives flag 4 to the nearest ones and
 *   takes it from the others; otherwise all get it. It then places the squad.
 * Evidence: func_168950 compares two floats for qsort, and func_167C30 puts
 *   members with flag 4 on the inner ring and members with flag 2 on the outer
 *   one. The class name is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1686F0; one complete USA placement
 */

/* LEVEL_02.REL:0x1686F0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x30];
    Vec4 position;
} Actor;

typedef struct {
    Actor *actor;
    char pad04[0x10];
    unsigned char flags;
    char pad15;
    unsigned char squad;
    char pad17;
} Member;

typedef struct {
    Member members[8];
    char padC0[0xC];
    unsigned char counts[0x10];
    unsigned char inner_limit;
} Group;

typedef struct {
    float distance;
    int index;
} Candidate;

extern float sqrtf(float x);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern int func_168950(const void *left, const void *right);
extern void func_167C30(Group *group, unsigned char squad, Vec4 *center);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Distance(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return Sqrt(dx * dx + dy * dy + dz * dz);
}

void func_1686F0(Group *group, unsigned char squad, Vec4 *center)
{
    Candidate candidates[8];
    unsigned int count = 0;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    int m;

    for (i = 0; i < 8; i++) {
        Member *member = &group->members[i];

        if ((member->flags & 2) && member->squad == squad) {
            candidates[count].index = i;
            candidates[count].distance = Distance(&member->actor->position, center);
            if (member->flags & 4) {
                candidates[count].distance -= 1.0f;
            }
            count++;
        }
    }
    if (group->inner_limit < group->counts[squad]) {
        qsort(candidates, count, sizeof(Candidate), func_168950);
        for (j = 0; j < group->inner_limit; j++) {
            group->members[candidates[j].index].flags |= 4;
        }
        for (k = group->inner_limit; k < group->counts[squad]; k++) {
            group->members[candidates[k].index].flags &= ~4;
        }
    } else {
        for (m = 0; m < group->counts[squad]; m++) {
            group->members[candidates[m].index].flags |= 4;
        }
    }
    func_167C30(group, squad, center);
}
