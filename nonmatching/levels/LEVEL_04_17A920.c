/* LEVEL_04:0x17A920 -- updates the phase and wobble for the callback in
 * the owner's second slot. The object's type 3 freezes the wobble phase.
 *
 * The pinned build links all 76 bytes at LEVEL_04. At LEVEL_08:0x185FE0
 * the default resolver first differs at +0x1C, a call to a local phase
 * helper. The second call also needs a placement binding. Reopen with
 * reviewed controls for both local call roles and the callback prototype
 * used by the two producers.
 */
typedef struct {
    char pad_00[0x128];
    float phase;
    char wobble[0x24];
} WobbleState;

typedef struct {
    char pad_00[0x45];
    unsigned char type;
    char pad_46[0x12];
    WobbleState *state;
} Object;

struct Wob;

extern void func_1F4D40(float *phase, int alternate);
extern void func_1F4960(struct Wob *wobble, int frozen);

void func_17A920(Object *object)
{
    WobbleState *state = object->state;

    func_1F4D40(&state->phase, 0);
    func_1F4960((struct Wob *)state->wobble, object->type == 3);
}
