/* USA LEVEL_04:0x1C5EF0, LEVEL_08:0x1EF070 and LEVEL_24:0x194B18.
 * Each +0xDC callback body is 700 bytes. Its following alignment word
 * belongs to the baseline. The symbols here carry the Metalis bindings.
 * Recheck the pinned links and all local bindings when WSL is available.
 */
typedef struct {
    char reserved_00[0x24];
    unsigned int draw_flags;
    float anchor[3];
    char reserved_34[0x14];
    float offset[3];
    char reserved_54[0x68];
    unsigned char drew_once;
    unsigned char did_state_32;
    char reserved_be;
    unsigned char captured_anchor;
} State;

typedef struct {
    char reserved_00[0x30];
    float position[3];
    char reserved_3c[9];
    unsigned char state_id;
    char reserved_46[0x12];
    State *state;
} Actor;

extern unsigned int D_0020F934;
extern unsigned int D_002225D8;
extern void func_165190(Actor *actor, unsigned char event);
extern void func_0804F8(void *actor, float *position, int joint);
extern int func_09C430(int index, int secondary);
extern void func_09D8C8(int context, float *position, unsigned int options,
                       unsigned int flags, int layer, float x_size, float y_size);

void func_1C5EF0(Actor *actor)
{
    State *state = actor->state;
    float position[3];
    unsigned int state_id;

    if (actor->state_id == 32 && !state->did_state_32) {
        func_165190(actor, 0xcc);
        state->did_state_32 = 1;
    }

    state_id = actor->state_id;
    if (state_id - 8 < 5) {
        func_0804F8(actor, position, 13);
        state->offset[0] = actor->position[0] - position[0];
        state->offset[1] = actor->position[1] - position[1];
        state->offset[2] = actor->position[2] - position[2];
    } else if (!state->captured_anchor && state_id == 18) {
        func_0804F8(actor, position, 8);
        state->anchor[0] = position[0];
        state->anchor[1] = position[1];
        state->anchor[2] = position[2];
        state->captured_anchor = 1;
    }

    if (!state->drew_once) {
        unsigned int flags;
        unsigned int options;

        func_0804F8(actor, position, 8);
        flags = state->draw_flags;
        options = D_002225D8;
        if (D_0020F934 & 1)
            func_09D8C8(func_09C430(0, 0), position, options, flags, 0,
                        0.22f, 0.22f);

        func_0804F8(actor, position, 10);
        options = D_002225D8;
        flags = state->draw_flags;
        if (D_0020F934 & 1)
            func_09D8C8(func_09C430(0, 0), position, options, flags, 0,
                        0.15f, 0.15f);

        func_0804F8(actor, position, 12);
        options = D_002225D8;
        flags = state->draw_flags;
        if (D_0020F934 & 1)
            func_09D8C8(func_09C430(0, 0), position, options, flags, 0,
                        0.15f, 0.15f);
        state->drew_once = 1;
    }
}
