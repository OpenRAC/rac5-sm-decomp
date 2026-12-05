/* LEVEL_01:0x078F20. Sets a field on the selected subobject layout. */
typedef struct {
    char pad00[0x48];
    void *state;
} StateOwner;

typedef struct {
    char pad00[0xDC];
    int fieldDC;
} ExtendedState;

extern int *func_0794D8(int key);

void func_078F20(StateOwner *object, int value)
{
    int *entry = func_0794D8((int)object);

    if (entry) {
        entry[1] = value;
    } else {
        ((ExtendedState *)object->state)->fieldDC = value;
    }
}
