/* RAC5 role
 * Symbol: func_148660
 * Name: EnterModeTwo
 * Kind: descriptive
 * Subsystem: Actors / State
 * Confidence: medium
 * Behavior: Runs func_062428 on the object with the data at D_002E5188 and
 *   D_001C5160 and func_166420 with mode 0, sets the mode byte to 2, adds flag
 *   0x20 and clears the timer. It then builds a 16-bit mask from the object
 *   flags and from three fields of the current model part, writes it to the
 *   object's pool entry when the handle is valid, and adds flags 0x10 and 0x20
 *   to the parent object when there is one. The second argument is not read.
 * Evidence: The handle is a 16-bit index and a pool number into the
 *   0x68-byte pools at D_001DE578, with 0xFFFF as the empty value, and the
 *   mask goes to offset 8 of the pool entry. The meaning of the mode, of the
 *   two calls and of the individual mask bits is still unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x148660; one complete USA placement
 */

/* LEVEL_19.REL:0x148660 */
typedef struct ModelPart {
    char pad_00[0xC];
    int shape_0C;
    int shape_10;
    int shape_14;
    char pad_18[0x34 - 0x18];
} ModelPart;

typedef struct Model {
    char pad_00[4];
    ModelPart *parts_04;
    char pad_08[0x3F - 0x08];
    unsigned char kind_3F;
} Model;

typedef struct PoolEntry {
    char pad_00[8];
    unsigned short mask_08;
    char pad_0A[6];
} PoolEntry;

typedef struct Pool {
    char pad_00[0x64];
    PoolEntry *entries_64;
} Pool;

typedef struct PoolHandle {
    unsigned short index;
    char pad_02;
    unsigned char pool;
} PoolHandle;

typedef struct Parent {
    char pad_00[0x64];
    unsigned int flags_64;
} Parent;

typedef struct State {
    Parent *parent_00;
    char pad_04[0x1C - 0x04];
    PoolHandle handle_1C;
} State;

typedef struct Object {
    char pad_00[0x40];
    Model *model_40;
    unsigned char part_44;
    unsigned char mode_45;
    char pad_46[0x58 - 0x46];
    State *state_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
    char pad_68[0x70 - 0x68];
    int timer_70;
} Object;

extern char D_002E5188[];
extern char D_001C5160[];
extern Pool D_001DE578[];
extern void func_062428(Object *object, char *animation, char *table);
extern void func_166420(Object *object, int mode);

static __inline__ void SetPoolMask(PoolHandle *handle, unsigned int mask)
{
    if (handle->index != 0xFFFF) {
        PoolEntry *entry = &D_001DE578[handle->pool].entries_64[handle->index];

        entry->mask_08 = mask;
    }
}

static __inline__ unsigned int CollisionMask(Object *object)
{
    Model *model = object->model_40;
    ModelPart *part = &model->parts_04[object->part_44];
    unsigned int base = object->flags_64 & 0x1420;
    unsigned int plain = base | 1;
    unsigned int shaped = base | 0x81;
    unsigned int mask;

    if (part->shape_0C != 0)
        mask = shaped;
    else
        mask = plain;
    if (part->shape_10 != 0)
        mask |= 0x100;
    if (part->shape_14 != 0)
        mask |= 0x200;
    if (model->kind_3F == 1)
        mask |= 0x800;
    if ((object->flags_64 >> 3) & 1)
        mask |= 0x400;
    return mask | 0x1018;
}

void func_148660(Object *object, int unused)
{
    State *state = object->state_58;
    unsigned int flags;

    func_062428(object, D_002E5188, D_001C5160);
    func_166420(object, 0);
    flags = object->flags_64 | 0x20;
    object->mode_45 = 2;
    object->flags_64 = flags;
    object->timer_70 = 0;
    SetPoolMask(&state->handle_1C, CollisionMask(object));
    if (state->parent_00 != 0) {
        state->parent_00->flags_64 |= 0x10;
        state->parent_00->flags_64 |= 0x20;
    }
}
