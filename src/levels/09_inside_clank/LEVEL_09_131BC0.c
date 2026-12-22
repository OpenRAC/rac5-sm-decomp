/* RAC5 role
 * Symbol: func_131BC0
 * Name: ResolveTargetConflict
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Compares the current target candidates of every pair of agents
 *   that still have some. At the first pair with the same target, unless both
 *   are at their last candidate, the agent with the larger distance moves on
 *   to its next candidate and the function returns 0; an agent that runs out
 *   of candidates is marked as exhausted. It returns 1 when no pair needs a
 *   change.
 * Evidence: The agent controller update fills the lists with targets and
 *   distances, repeats this pass up to 40 times, and assigns the candidate at
 *   each list's index. The number of agents is read from the controller at
 *   0x58 of D_001F0C04. The first argument is not used.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x131BC0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x131BC0 */
typedef struct {
    int value;
    float distance;
} Hit;

typedef struct {
    Hit hits[8];
    unsigned int count;
    unsigned int index;
    unsigned char exhausted;
    char pad_49[3];
} HitList;

typedef struct {
    char pad_00[0x24];
    unsigned char count;
} Controller;

typedef struct {
    char pad_00[0x58];
    Controller *controller;
} Object;

extern Object *D_001F0C04;

static __inline__ void Advance(HitList *list)
{
    list->index++;
    if (list->index == list->count) {
        list->exhausted = 1;
        list->index = 0;
    }
}

int func_131BC0(Object *object, HitList *lists)
{
    Controller *controller = D_001F0C04->controller;
    HitList *a;
    HitList *b;
    int i;
    int j;

    for (i = 0; i < controller->count - 1; i++) {
        a = &lists[i];
        if (a->count == 0 || a->exhausted != 0)
            continue;
        for (j = i + 1; j < controller->count; j++) {
            b = &lists[j];
            if (b->count == 0 || b->exhausted != 0)
                continue;
            if (a->hits[a->index].value != b->hits[b->index].value)
                continue;
            if (a->index == a->count - 1 && b->index == b->count - 1)
                continue;
            if (a->hits[a->index].distance > b->hits[b->index].distance)
                Advance(a);
            else
                Advance(b);
            return 0;
        }
    }
    return 1;
}
