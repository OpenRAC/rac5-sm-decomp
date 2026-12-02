/*
 * Wobble callback. The pinned link matches in LEVEL_04.
 * LEVEL_08 differs first at +0x1C and needs reviewed bindings for both local calls.
 */
typedef struct Wob {
    char pad_00[0x0C];
    float rate_0C;
    float lift_10;
    float phase_14;
    float amp_18;
    float to_1C;
    float from_20;
} Wob;

typedef struct {
    unsigned char reserved[0x88];
    float phase_input;
    Wob wobble;
} ObjectState;

typedef struct {
    unsigned char reserved[0x45];
    unsigned char mode;
    unsigned char reserved_46[0x58 - 0x46];
    ObjectState *state;
} Object;

extern void func_1F4D40(const float *phase, int mode);
extern void func_1F4960(Wob *wobble, int frozen);

void func_17CA40(Object *object)
{
    ObjectState *state = object->state;

    func_1F4D40(&state->phase_input, 0);
    func_1F4960(&state->wobble, object->mode == 3);
}
