struct TriggerVolume;

/* USA LEVEL_02:0x1D4ED0 -- selects a StoneIdol target that is enabled and lies
 * inside the trigger volume. The selection byte holds 0xFF on failure.
 * The pinned GNU EE and SN link reproduce all 188 body bytes with no difference.
 * Reopen for integration after forwarding the point in the accepted predicate
 * callers and reviewing the nonempty target-group invariant.
 */
typedef struct Candidate Candidate;

typedef struct {
    Candidate *candidate;
    char pad04[0x0C];
} Slot;

typedef struct {
    char pad00[0x54];
    Slot *slots;
} CandidateGroup;

struct Candidate {
    char pad00[0x30];
    float position[3];
    char pad3C[0x64 - 0x3C];
    unsigned int flags;
};

typedef struct {
    char pad00[0x10];
    const struct TriggerVolume *trigger;
    char pad14[0x30 - 0x14];
    CandidateGroup *group;
    char pad34[0x48 - 0x34];
    unsigned char selection;
} State;

typedef struct {
    char pad00[0x54];
    State *state;
} Object;

extern void *func_1D9570(void *group);
extern int func_08B060(const struct TriggerVolume *volume, const float *point);

static __inline__ unsigned int find_slot(CandidateGroup *group, Candidate *candidate)
{
    Slot *slot = group->slots;
    unsigned int index = 0;

    do {
        if (slot->candidate == candidate)
            return index;
        ++index;
        ++slot;
    } while (index < 7);
    return 0xFF;
}

int func_1D4ED0(Object *object)
{
    State *state = object->state;
    unsigned int attempt = 0;

    state->selection = 0xFF;
    do {
        Candidate *candidate = func_1D9570(state->group);

        if (!(candidate->flags & 0x20) &&
            func_08B060(state->trigger, candidate->position)) {
            state->selection = find_slot(state->group, candidate);
            break;
        }
        ++attempt;
    } while (attempt < 7);
    return state->selection != 0xFF;
}
