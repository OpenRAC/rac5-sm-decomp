/* USA LEVEL_02.REL 0x166B80, 340-byte candidate.
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 292 bytes, 76 differing words, first at +0x20.
 * The relocation helper and loop differ. The named rand call has a
 * shifted offset even with the GPR-before-FPR save route.
 * To reopen, recover required/optional relocation helper and signed
 * remainder loop with its original scheduling and named import site.
 */

struct LinkedObject {
    char pad[0x40];
    void *class_data;
};

typedef union {
    unsigned int offset;
    struct LinkedObject *object;
} Link;

typedef struct {
    Link root;
    float radius;
    char pad[0x18];
    Link optional, secondary;
    unsigned int timers[6];
} State;

typedef struct {
    char pad[0x45];
    unsigned char mode;
    char gap[0xe];
    State *state;
} Object;

extern int D_0021BD54;
extern int rand(void);
extern unsigned int func_1FFF10(float time);

int func_166B80(Object *object)
{
    State *state = object->state;
    struct LinkedObject *target;
    unsigned int i;

    if (state->root.offset == 0)
        return 0;
    state->root.offset += (unsigned int)D_0021BD54;
    if (state->optional.offset != 0) {
        target = (struct LinkedObject *)((unsigned int)D_0021BD54 + state->optional.offset);
        if (target->class_data == 0) {
            state->optional.object = 0;
            return 0;
        }
        state->optional.object = target;
    }
    if (state->secondary.offset != 0) {
        state->secondary.offset += (unsigned int)D_0021BD54;
        object->mode = 0;
    } else {
        object->mode = 1;
    }

    state->radius *= state->radius;
    for (i = 0; i < 6; i++) {
        float time = ((rand() % 30 + 30) * 2) * 0.016666999086737633f;
        state->timers[i] = func_1FFF10(time * 30.0f);
    }
    return 1;
}
