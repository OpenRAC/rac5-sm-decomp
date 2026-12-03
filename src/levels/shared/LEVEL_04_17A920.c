/* Update the phase and wobble for the registered actor state. */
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

extern void func_1F4D40(const float *phase, int alternate);
extern void func_1F4960(struct Wob *wobble, int frozen);

void func_17A920(void *actor_ptr)
{
    Object *object = actor_ptr;
    WobbleState *state = object->state;

    func_1F4D40(&state->phase, 0);
    func_1F4960((struct Wob *)state->wobble, object->type == 3);
}
