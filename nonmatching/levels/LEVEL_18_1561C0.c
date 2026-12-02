/* USA LEVEL_18 1561C0. Pinned GNU EE links 516 of 504 bytes.
 * There are 124 differing words from +0x0. Reopen with the update callback's
 * float contract and the original registration and extent lifetimes.
 */
typedef struct Object Object;
typedef struct Registration Registration;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Bounds;

typedef struct {
    char pad00[0xC];
    int flag0C;
    int flag10;
    int flag14;
    char pad18[0x34 - 0x18];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x3F - 8];
    unsigned char style;
} Model;

struct Registration {
    Registration *next;
    char pad04[0xF - 4];
    unsigned char poolIndex;
    Object *object;
    Registration **previous;
};

typedef struct {
    char pad00[4];
    Registration registration;
    char pad1C[0x2C - 0x1C];
    unsigned char registered;
} State;

typedef struct {
    char data[0x68];
} CellPool;

struct Object {
    char pad00[0x40];
    Model *model;
    unsigned char modelIndex;
    unsigned char mode;
    char pad46[0x58 - 0x46];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

extern CellPool D_001DE778[];
extern void func_1568D0(float dt, Object *object);
extern int func_156C70(char *object);
extern void func_156B28(Object *object);
extern void func_156620(Object *object, int mode);
extern int func_073F50(void *lo, void *hi, void *object);
extern void func_085AA0(CellPool *pool, Registration *registration,
                        Bounds *lo, Bounds *hi, unsigned int flags);

static inline void Unlink(Registration *record)
{
    if (record->previous != 0) {
        *record->previous = record->next;
        if (record->next != 0)
            record->next->previous = record->previous;
        record->previous = 0;
    }
}

void func_1561C0(float dt, Object *object)
{
    State *state = object->state;

    if (object->mode == 4)
        object->mode = 0;
    if (object->mode == 2) {
        func_1568D0(dt, object);
        return;
    }
    if (object->mode == 3) {
        if (func_156C70((char *)object) == 0)
            func_156B28(object);
        else
            func_156620(object, 2);
        return;
    }
    if (object->mode == 1 && state->registered != 0) {
        Bounds lo;
        Bounds hi;
        Model *model = object->model;
        ModelEntry *entry = &model->entries[object->modelIndex];
        Registration *record = &state->registration;
        unsigned int base = object->flags & 0x1420;
        unsigned int flags = base | 1;
        unsigned int special = (object->flags >> 3) & 1;

        if (entry->flag0C != 0)
            flags = base | 0x81;
        if (entry->flag10 != 0)
            flags |= 0x100;
        if (entry->flag14 != 0)
            flags |= 0x200;
        if (model->style == 1)
            flags |= 0x800;
        if (special)
            flags |= 0x400;

        if (func_073F50(&lo, &hi, record->object)) {
            float dx = hi.x - lo.x;
            float dz = hi.z - lo.z;
            int far;

            if (dx > 8.0f || dz > 8.0f)
                far = 1;
            else
                far = 0;
            Unlink(record);
            record->poolIndex = far;
            func_085AA0(&D_001DE778[far], record, &lo, &hi, flags);
        }
        else {
            Unlink(&state->registration);
        }
    }
}
