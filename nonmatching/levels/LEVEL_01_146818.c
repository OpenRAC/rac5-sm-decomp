/* USA LEVEL_01.REL at 0x146818. Retained C candidate.
 * Pinned link: 220 of 220 bytes, 23 differing words, first at +0x48.
 * Reopen when this check is possible. Identify the class variants that select both constants and recover the mode branch.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x40];
    unsigned int remaining;
} Slot;

typedef struct {
    char pad_00[0xF8];
    int selector;
} Owner;

typedef struct {
    Owner *owner;
    Vec3 position;
    char pad_10[4];
    float timer;
    float factor;
} State;

typedef struct {
    char pad_00[0x24];
    unsigned int kind;
} Descriptor;

typedef struct {
    char pad_00[0x40];
    Descriptor *descriptor;
    char pad_44[1];
    unsigned char state;
    char pad_46[0x12];
    State *data;
} Instance;

extern int func_024628(int category, int selector);
extern int D_0021A7F0;
extern unsigned char D_00230F30[];

void func_146818(Instance *instance, const Vec3 *position)
{
    if (instance->descriptor->kind == 0x802FD8C8U) {
        State *state = instance->data;
        Slot *slot = (Slot *)func_024628(6, state->owner->selector);

        state->position.x = position->x;
        state->position.y = position->y;
        state->position.z = position->z;
        --slot->remaining;
        state->factor = 0.700013935565948486328125f;
        state->timer = 6.00023937225341796875f;
        instance->state = 5;
        if (D_0021A7F0 == 9 &&
            (unsigned int)(D_00230F30[0xD] - 1) < 63)
            D_00230F30[0xD] = 128;
    }
}
