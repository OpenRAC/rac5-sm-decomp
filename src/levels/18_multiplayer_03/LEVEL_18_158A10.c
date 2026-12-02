/* Deferred phase update for the multiplayer switcher in USA LEVEL_18.REL. */
typedef struct {
    char pad00[0x68];
    unsigned int flags;
    char pad6C[0x2C];
    float phase;
    char pad9C[0x5C];
} Record;

typedef struct {
    char pad00[0xC];
    Record *records;
} Subobject;

typedef struct {
    char pad00[4];
    Subobject *subobject;
    char pad08[0x2C];
} BankEntry;

typedef struct {
    char pad00[4];
    BankEntry *entries;
} Bank;

typedef struct {
    char pad00[0x34];
    float phase;
    char pad38[0xB];
    unsigned char flag;
} SwitcherState;

typedef struct {
    char pad00[0x40];
    Bank *bank;
    unsigned char index;
    char pad45[2];
    unsigned char direction;
    char pad48[0x10];
    SwitcherState *state;
} Switcher;

extern void func_076988(Switcher *, Subobject *, int, unsigned int, int, int, int);
extern int func_084D50(Record *, int, int, int);

void func_158A10(void *argument)
{
    Switcher *object = argument;
    Subobject *subobject = object->bank->entries[object->index].subobject;
    SwitcherState *state = object->state;
    Record *record = &subobject->records[4];

    if (state->flag) {
        record->flags = (record->flags & ~0x40u) | 4u;
        record->phase = state->phase;
    } else {
        record->flags = (record->flags | 0x40u) & ~4u;
        record->phase = 0.0f;
    }
    func_076988(object, object->bank->entries[object->index].subobject, 0, 0xFFFFFFFDu, 1, 0, 1);
    func_084D50(record, 0, object->direction, 1);
    func_076988(object, object->bank->entries[object->index].subobject, 0, 2, 0, 0, 1);
}
