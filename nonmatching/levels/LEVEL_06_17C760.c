/* USA LEVEL_06:0x17C760, 788-byte body.
 * pinned, gnu-ee-trial, -O2 -G0. 760 bytes, 168 differing words,
 * first difference +0x2C.
 * Reopen: Recover the two explicit selection-refresh blocks and the shared
 * page bases; the inlined helper collapses their separately scheduled
 * paths.
 */
typedef struct Object Object;
typedef struct {
    void *trigger;
    Object *flagged;
    Object *remove;
    Object *reset;
} Info;

struct Object {
    unsigned char padding00[0x45];
    unsigned char phase;
    unsigned char step;
    unsigned char padding47[0x0D];
    Info *info;
    unsigned char padding58[0xC];
    unsigned int flags;
    unsigned char padding68[8];
    float remaining;
};

typedef struct {
    unsigned char padding00[8];
    int preferred;
    int selected;
    int confirmed;
    int alternate;
} Selection;

typedef struct {
    unsigned char padding00[0x30];
    float position[3];
    unsigned char padding3C[0x95C];
    Selection selection;
} World;

typedef struct {
    unsigned char padding00[0x10512];
    unsigned char progress;
} SaveData;

extern World D_00221EC0;
extern unsigned char D_001F76C4;
extern SaveData *D_001E2EAC;
extern char D_0030A320[];
extern char D_0017CA78[];
extern unsigned int func_0258B8(int index, unsigned int mask);
extern void func_17DF58(Object *object);
extern int func_0235D0(int category, int selector);
extern int func_0235F8(int category, int selector);
extern void func_0237A0(int category, int selector);
extern int func_023828(unsigned int category, int value, int selector, int apply);
extern void func_076268(Object *object, int notify);
extern int func_07D818(void *trigger, const float *position);
extern void func_17DE30(Object *object);
extern void func_0B0F78(int context, unsigned char duration, float value);
extern int func_127FA0(void *table, int key, int value);
extern void func_025930(int index, unsigned char set, unsigned char clear);

static inline void select_slot(Selection *selection)
{
    if (func_0235F8(selection->preferred, -1)) {
        selection->selected = 2;
        selection->alternate = 1;
    } else if (func_0235F8(selection->alternate, -1)) {
        int previous = selection->alternate;
        selection->alternate = 1;
        selection->selected = previous;
    } else {
        selection->alternate = 0;
        selection->selected = 1;
    }
}

void func_17C760(Object *object)
{
    Info *info = object->info;
    unsigned int progress;
    unsigned int slot;
    Selection *selection;

    if (object->phase == 0) {
        progress = func_0258B8(0x4C, 0xFF);
        if (object->step == 0) {
            func_17DF58(info->reset);
            if (progress < 3) {
                for (slot = 2; slot < 16; slot++) {
                    if (!func_0235D0(slot, -1)) {
                        func_023828(slot, 2, -1, 1);
                    } else if (func_0235F8(slot, -1) && slot != 12) {
                        func_0237A0(slot, -1);
                    }
                }
                selection = &D_00221EC0.selection;
                if (progress != 0) {
                    func_023828(2, 1, -1, 1);
                    select_slot(selection);
                    if (func_0235F8(3, -1))
                        func_023828(3, 1, -1, 1);
                    select_slot(selection);
                } else {
                    selection->alternate = 0;
                    selection->selected = 1;
                }
            }
            func_076268(info->remove, 1);
            object->step = 1;
        } else if (object->step == 1) {
            if (D_00221EC0.selection.confirmed == 1)
                object->step = 2;
            D_00221EC0.selection.confirmed = 1;
        }
        if (D_001F76C4 == 0 && func_07D818(info->trigger, D_00221EC0.position)) {
            info->flagged->flags |= 0x200000u;
            object->remaining = 245.0f;
            object->phase = 1;
            D_001F76C4 = 1;
            func_17DE30(info->reset);
        }
    } else if (object->phase == 1) {
        object->remaining -= 0.033333335f;
        func_0B0F78(0x2BE, 0x5A, object->remaining);
        func_127FA0(D_0030A320, (int)D_0017CA78, (int)object);
    }

    {
        SaveData *save = D_001E2EAC;
        if (func_0258B8(0x4C, 0xFF) < save->progress)
            func_025930(0x4C, D_001E2EAC->progress, 0xFF);
    }
}
