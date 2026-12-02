/* USA LEVEL_04.REL [0x17BAA8, 0x17BAF4), object wobble callback.
 * The pinned GNU EE route with -O2 -G0 reproduces all 76 bytes in Metalis.
 * The Dayni Moon placement differs at +0x1C and +0x30 using the reference bindings.
 * Reopen with accepted controls for both calls and typed registrations.
 */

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

extern void func_1F4D40(float *amount, int mode);
extern void func_1F4960(Wob *wobble, int frozen);

void func_17BAA8(Object *object)
{
    State *data = object->data;

    func_1F4D40(&data->amount, 0);
    func_1F4960(&data->wobble, object->state == 3);
}
