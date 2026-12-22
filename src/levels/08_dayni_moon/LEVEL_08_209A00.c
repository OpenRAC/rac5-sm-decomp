/* RAC5 role
 * Symbol: func_209A00
 * Name: SelectTargetByProgress
 * Kind: descriptive
 * Subsystem: AI / Targeting
 * Confidence: high
 * Behavior: Computes a reach between the near and the far value of the
 *   settings from the counter of the state divided by the full count, at most
 *   1. It then asks for a target around the entity's position from distance
 *   zero up to that reach, inside the cosine range from the settings value to
 *   1, leaving out the given entity, and returns the slot found or null.
 * Evidence: func_1FA3F0 selects the nearest slot of an owner between two
 *   squared distances and two cosines; the reach is squared before the call.
 *   The caller LEVEL_04_165978 passes settings whose value at 0x18 is the full
 *   charge of its meter. What the counter at 0xCC measures for other callers
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x209A00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x209A00 */
typedef struct Owner Owner;
typedef struct Slot Slot;

typedef struct {
    char pad00[0xCC];
    unsigned int count;
} State;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Entity;

typedef struct {
    char pad00[0xC];
    float near_reach;
    float far_reach;
    float min_cos;
    unsigned int full_count;
} Settings;

extern Slot *func_1FA3F0(Owner *owner, Entity *self, Vec3 *position, float *distance, Entity *ignored, float min_squared, float max_squared,
                         float min_cos, float max_cos);

static __inline__ float ToFloat(const unsigned int *value)
{
    return *value;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float Progress(const State *state, const Settings *settings)
{
    float limit = 1.0f;
    float ratio = ToFloat(&state->count) / ToFloat(&settings->full_count);

    return *Min(&limit, &ratio);
}

Slot *func_209A00(State *state, Entity *self, Owner *owner, Settings *settings, Entity *ignored)
{
    float reach = (settings->far_reach - settings->near_reach) * Progress(state, settings) + settings->near_reach;

    return func_1FA3F0(owner, self, &self->position, 0, ignored, 0.0f, reach * reach, settings->min_cos, 1.0001000165939331f);
}
