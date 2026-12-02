/* USA LEVEL_02.REL 0x1D1CF8. Unaccepted reconstruction.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link 356/360 bytes, 74 differing words.
 * First differing word +0x2C.
 * Standalone comparison covers 4 placements using the representative local bindings.
 * Reopen when evidence supports this next step.
 * Recover the path-update argument contracts and settle a binding for the four per-module local calls.
 */
/* Replaces the previously tracked record when the new record passes its probe. */
typedef struct {
    char pad00[0x20];
    float direction[3];
    char pad2C[4];
    float position[4];
    char pad40[6];
    unsigned char flags;
} Target;

typedef struct {
    char pad00[0x2F];
    unsigned char use_state_update;
    char pad30[4];
    void *probe;
} State;

typedef struct {
    char pad00[0x164];
    Target *target;
} Tracking;

typedef struct {
    char pad00[0x20];
    unsigned int key;
    char pad24[0x10];
} Kind;

typedef struct {
    char pad00[4];
    Kind *kinds;
} Kinds;

typedef struct {
    char pad00[0x30];
    float position[4];
    Kinds *kinds;
    unsigned char kind;
    unsigned char state_id;
    char pad46[0xE];
    State *state;
    Tracking *tracking;
} Actor;

extern int func_08B060(void *probe, float *position);
extern unsigned char func_033F80(unsigned char *state, float *position,
                                 int origin, int argument);
extern int func_032818(void *actor, float *position, int origin);
extern void func_1D2468(void *actor, unsigned char from, unsigned char to);

void func_1D1CF8(void *object, void *candidate)
{
    Actor *actor = object;
    Target *target = candidate;
    Tracking *tracking = actor->tracking;
    State *state = actor->state;
    float *point;
    float position[4];

    if (tracking->target == target || (target->flags & 2))
        return;
    point = target->position;
    if (func_08B060(state->probe, point) == 0)
        return;

    if (tracking->target != 0)
        tracking->target->flags &= ~2;
    tracking->target = target;
    position[0] = point[0];
    position[1] = point[1];
    position[2] = point[2];
    position[3] = point[3];

    if (actor->kinds->kinds[actor->kind].key == 0x9B63BF4Du) {
        position[0] += target->direction[0] * -1.25f;
        position[1] += target->direction[1] * -1.25f;
        position[2] += target->direction[2] * -1.25f;
    }
    if (state->use_state_update)
        func_033F80((unsigned char *)state, position,
                     (int)(unsigned long)actor->position, 0);
    else
        func_032818(actor, position, (int)(unsigned long)actor->position);

    func_1D2468(actor, actor->state_id, 7);
}
