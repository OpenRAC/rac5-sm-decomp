/* RAC5 role
 * Symbol: func_12E600
 * Name: AgentController_Activate
 * Kind: descriptive
 * Subsystem: AI / Agents
 * Confidence: high
 * Behavior: Activates the agent controller. It looks up the object group
 *   with the key 0x462E4E09, stores it in the controller data and returns 0
 *   when the group is missing or empty. Otherwise it clears the two agent
 *   counters, sets the limit to the larger of the group size and 8, and
 *   returns 1.
 * Evidence: The class table names this slot AgentController::activate. The
 *   three byte fields are the count, the limit and the armed count that the
 *   update function of the controller uses on the same record. The limit keeps
 *   only the low byte of the larger value.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x12E600; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x12E600 */
typedef struct {
    unsigned int value;
} Count;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[8];
    Count count;
    char pad34[0x10];
} Group;

typedef struct {
    char pad00[0x34];
    Group *groups;
    unsigned int count;
} Table;

typedef struct {
    char pad00[0x20];
    Group *group;
    unsigned char count;
    unsigned char limit;
    unsigned char armed;
} Data;

typedef struct {
    char pad00[0x58];
    Data *data;
} Object;

extern Table *D_001D7A10;

static __inline__ Group *FindGroup(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001D7A10->count; i++) {
        if (D_001D7A10->groups[i].key == key) {
            return &D_001D7A10->groups[i];
        }
    }
    return 0;
}

static __inline__ const Count *Max(const Count *a, const Count *b)
{
    if (a->value < b->value) {
        return b;
    }
    return a;
}

int func_12E600(Object *object)
{
    Data *data = object->data;
    Count least;
    unsigned char limit;

    data->group = FindGroup(0x462E4E09);
    if (data->group == 0 || data->group->count.value == 0) {
        return 0;
    }
    least.value = 8;
    limit = Max(&data->group->count, &least)->value;
    data->count = 0;
    data->limit = limit;
    data->armed = 0;
    return 1;
}
