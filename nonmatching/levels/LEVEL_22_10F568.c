/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_22.REL:10F568 876/820 B, 218 different words, first +0x0.
 * LEVEL_23.REL:136088 876/820 B, 218 different words, first +0x0.
 * Retry when the following can be checked against retail.
 * Recover the lifetime of the candidate scale and the two byte counters around the nested loop and fallback.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Candidate Candidate;

typedef struct {
    char pad00[0x10];
    Candidate *candidates[4];
    float scale, limit;
} Settings;

typedef struct {
    Vec3 points[6];
    char pad48[0x0C];
    Vec3 reference;
    float inverseDistance[6];
    char pad78[0x0C];
    unsigned char valid[6];
} State;

typedef struct {
    char pad00[0x54];
    Settings *settings;
    State *state;
} Object;

extern float sqrtf(float);
extern float fabsf(float);
extern int func_0133B0(Vec3 *, Candidate *, Vec3 *, int, float *, float *, float *);
extern int func_10F910(Vec3 *, Candidate *, float *, float *, int, float);
extern float func_0FAA60(Vec3 *, Vec3 *, Vec3 *, Vec3 *);

static __inline__ void blend(Vec3 *out, const Vec3 *start, const Vec3 *end, float t)
{
    float remaining = 1.0f - t;
    out->x = start->x * remaining + end->x * t;
    out->y = start->y * remaining + end->y * t;
    out->z = start->z * remaining + end->z * t;
}

int func_10F568(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;
    Vec3 samples[4], values[4];
    Vec3 point;
    float limit, first, second;
    float parameter, positive, clamped, dx, dy, dz, distance;
    unsigned char i = 0, j, count = 0, pair = 0;
    Candidate **slot;

    do {
        slot = &settings->candidates[i];
        if (*slot) {
            limit = settings->limit;
            if (func_0133B0(&samples[count], *slot, &state->reference, 0, &limit, &first, &second)
                && func_10F910(&values[count], *slot, &first, &second, 0, settings->scale))
                ++count;
        }
        ++i;
    } while (i < 4);

    for (i = 0; i < count; ++i) {
        for (j = i + 1; j < count; ++j) {
            parameter = func_0FAA60(&point, &samples[i], &samples[j], &state->reference);
            positive = parameter + fabsf(parameter);
            clamped = ((positive + 2.0f) - fabsf(2.0f - positive)) * 0.25f;
            blend(&point, &samples[i], &samples[j], parameter);
            state->points[pair].x = values[i].x * (1.0f - clamped) + values[j].x * clamped;
            state->points[pair].y = values[i].y * (1.0f - clamped) + values[j].y * clamped;
            state->points[pair].z = values[i].z * (1.0f - clamped) + values[j].z * clamped;
            state->valid[pair] = 1;
            dx = state->reference.x - point.x;
            dy = state->reference.y - point.y;
            dz = state->reference.z - point.z;
            distance = sqrtf(dx * dx + dy * dy + dz * dz);
            if (distance > 0.0f)
                state->inverseDistance[pair] = 1.0f / distance;
            else
                state->inverseDistance[pair] = 10000.0f;
            ++pair;
        }
    }
    return 1;
}
