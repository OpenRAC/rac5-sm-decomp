/*
 * USA LEVEL_01:0x176488. Advances the phase for each orbit entry in the
 * lightweight group list, then wraps it into the range [-pi, pi).
 *
 * The LEVEL_01 trial links 416 of 432 bytes. The first difference is +0x10.
 * Recheck the entry-stride lifetime in the outer loop and the fmodf argument setup.
 */

typedef struct {
    unsigned char pad00[0x0E];
    unsigned char reverse;
} OrbitConfig;

typedef struct {
    float period;
} OrbitState;

typedef struct {
    unsigned char pad00[0x54];
    OrbitConfig *config;
    OrbitState *state;
} OrbitObject;

typedef struct {
    OrbitObject *object;
    float degreesPerSecond;
    unsigned char pad08[4];
    float phase;
    unsigned char pad10[0x0C];
} OrbitEntry;

typedef struct OrbitGroup {
    struct OrbitGroup *next;
    unsigned char pad04[8];
    OrbitEntry *entries;
    int count;
} OrbitGroup;

typedef struct {
    unsigned char pad00[8];
    OrbitGroup *groups;
} OrbitBatch;

extern float fmodf(float x, float y);

void func_176488(OrbitBatch *batch)
{
    OrbitGroup *group = batch->groups;
    const float pi = 3.141592741f;
    const float turn = 6.283185482f;

    while (group != 0) {
        OrbitEntry *entry = group->entries;
        OrbitEntry *end = entry + group->count;
        do {
            OrbitObject *object = entry->object;
            OrbitState *state = object->state;
            float phase;

            if (object->config->reverse) {
                entry->phase -= (entry->degreesPerSecond * pi / 180.0f) * 0.0333333351f;
                if (entry->phase < -pi) {
                    entry->phase += state->period;
                }
            } else {
                entry->phase += (entry->degreesPerSecond * pi / 180.0f) * 0.0333333351f;
                if (state->period - pi < entry->phase) {
                    entry->phase -= state->period;
                }
            }
            phase = fmodf(entry->phase, turn);
            if (phase < -pi) {
                phase += turn;
            } else if (pi <= phase) {
                phase -= turn;
            }
            entry->phase = phase;
            entry++;
        } while (entry != end);

        group->count = end - group->entries;
        group = group->next;
    }
}
