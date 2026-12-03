/* Update the phase and wobble for the registered actor state. */
typedef struct Wob {
    char pad_00[0xC];
    float rate_0C;
    float lift_10;
    float phase_14;
    float amp_18;
    float to_1C;
    float from_20;
} Wob;

typedef struct {
    char pad_00[0xD8];
    float amount;
    Wob wobble;
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x58 - 0x46];
    State *data;
} Object;

extern void func_1F4D40(const float *amount, int mode);
extern void func_1F4960(Wob *wobble, int frozen);

void func_17BAA8(void *actor_ptr)
{
    Object *object = actor_ptr;
    State *data = object->data;

    func_1F4D40(&data->amount, 0);
    func_1F4960(&data->wobble, object->state == 3);
}
