/* USA LEVEL_01.REL at 0x1C1C40. Tests the nonzero option default.
 * Pinned GNU EE and SN link yields 436 bytes with 28 differing words.
 * First difference at +0x44. Tests the original zero-test selection polarity.
 * Reopen with evidence for the flag values and origin pointer live ranges.
 */

typedef struct {
    float x;
    float y;
    float z;
} Position;

typedef struct {
    Position position;
    float w;
} PositionSlot;

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[0x1C];
} ConfigurationRecord;

typedef struct {
    char pad_00[4];
    ConfigurationRecord *records;
    char pad_08[0x37];
    unsigned char selector;
} Configuration;

typedef struct Object Object;
typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} SlotOwner;

typedef struct {
    char pad_00[0x30];
    SlotOwner *slot_owner;
} Info;

typedef struct {
    char pad_00[3];
    unsigned char active_entry;
    Object *origin;
    Position near_offset;
    Position far_offset;
    unsigned char entry;
    char pad_21;
    unsigned short flags;
} SpawnState;

typedef struct {
    char pad_00[0x10];
    SpawnState spawn;
    char pad_34[0x50];
    unsigned char slot;
} Device;

struct Object {
    char pad_00[0x30];
    PositionSlot origin;
    Configuration *configuration;
    unsigned char configuration_index;
    unsigned char state;
    char pad_46[0xE];
    Info *info;
    Device *device;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char data[0x68];
} SpawnEntry;

extern SpawnEntry D_0022F6F8[];
extern void func_095270(SpawnEntry *entry, SpawnState *spawn,
                        PositionSlot *near_position, PositionSlot *far_position,
                        unsigned int flags);
extern int func_16CDE8(SlotOwner *table, Object *owner, int extra,
                       float f10, float f14);

void func_1C1C40(Object *object)
{
    Device *device = object->device;
    Info *info = object->info;
    SpawnState *spawn = &device->spawn;
    Object *origin = spawn->origin;
    const Position *near_offset = &device->spawn.near_offset;
    const Position *far_offset = &device->spawn.far_offset;
    const Position *origin_position = &origin->origin.position;
    PositionSlot near_position;
    PositionSlot far_position;
    ConfigurationRecord *record;
    unsigned int flags;
    unsigned int origin_flags;
    unsigned char entry;

    near_position.position.x = near_offset->x + origin_position->x;
    near_position.position.y = near_offset->y + origin_position->y;
    near_position.position.z = near_offset->z + origin_position->z;
    far_position.position.x = far_offset->x + origin_position->x;
    far_position.position.y = far_offset->y + origin_position->y;
    far_position.position.z = far_offset->z + origin_position->z;

    record = &origin->configuration->records[origin->configuration_index];
    origin_flags = origin->flags;
    flags = (origin_flags & 0x1420) | 0x81;
    if (!record->option_0C)
        flags = (origin_flags & 0x1420) | 1;
    if (record->option_10)
        flags |= 0x100;
    if (record->option_14)
        flags |= 0x200;
    if (origin->configuration->selector == 1)
        flags |= 0x800;
    if ((origin_flags >> 3) & 1)
        flags |= 0x400;
    entry = spawn->entry;
    spawn->active_entry = entry;
    func_095270(&D_0022F6F8[entry], spawn, &near_position, &far_position,
                flags | spawn->flags);

    if (info->slot_owner) {
        device->slot = func_16CDE8(info->slot_owner, object, (int)info, 0.6f, 0.8f);
        if (object->state == 5)
            info->slot_owner->slots[device->slot].flags |= 4;
    }
}
