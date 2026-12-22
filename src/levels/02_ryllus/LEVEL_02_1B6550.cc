/* RAC5 role
 * Symbol: func_1B6550
 * Name: IsTargetEntryNear
 * Kind: descriptive
 * Subsystem: Moby / Target slots
 * Confidence: medium
 * Behavior: Takes the slot index kept in the target record of the object.
 *   When the index is not 0xFF and the slot holds an entry whose flag 0x20 is
 *   clear, it copies the entry position, tests it against the volume of the
 *   target and returns whether the entry is within 25 units of the object in
 *   the horizontal plane. Returns 0 in every other case.
 * Evidence: func_08B060 is the point-in-volume test and gets the volume at
 *   0x2C of the target and the copied position. The slot table has 16-byte
 *   slots with the entry pointer first, as in LEVEL_02:0x1D49F8. The caller
 *   LEVEL_02:0x1B6650 uses the result to choose the next state. What the
 *   entries are is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B6550; one complete USA placement
 */

/* LEVEL_02.REL:0x1B6550 */
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Entry {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x24];
    unsigned int flags;
};

struct Slot {
    Entry *entry;
    int pad04[3];
};

struct SlotTable {
    char pad00[0x54];
    Slot *slots;

    Slot *At(unsigned char index)
    {
        return &slots[index];
    }

    bool IsLive(unsigned char index)
    {
        return index != 0xFF && At(index)->entry != 0 && !(At(index)->entry->flags & 0x20);
    }
};

struct TriggerVolume;

struct Target {
    char pad00[0x2C];
    const TriggerVolume *volume;
    char pad30[0x30];
    SlotTable *table;
    char pad64[5];
    unsigned char slot;
};

struct Object {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x14];
    Target *target;
};

extern "C" int func_08B060(const TriggerVolume *volume, const float *point);

inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

extern "C" bool func_1B6550(Object *object)
{
    Vec4 point;
    Target *target = object->target;
    SlotTable *table = target->table;

    if (target->slot != 0xFF) {
        if (table->IsLive(target->slot)) {
            Copy(&point, &table->At(target->slot)->entry->pos);
            if (func_08B060(target->volume, &point.x)) {
                float dx = object->pos.x - point.x;
                float dz = object->pos.z - point.z;

                return dx * dx + dz * dz <= 625.0f;
            }
        }
    }
    return false;
}
