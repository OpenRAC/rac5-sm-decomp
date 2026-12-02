/* Return the scaled MonsterRam amount when its state permits it. */
typedef struct {
    unsigned char pad_00[0x3D];
    unsigned char suppress;
} State;

typedef struct {
    unsigned char pad_00[0x54];
    State *state;
} Object;

extern int func_21D900(float scale);

int func_1C2758(const Object *object)
{
    if (object->state->suppress) {
        return 0;
    }
    return func_21D900(0.6f);
}
