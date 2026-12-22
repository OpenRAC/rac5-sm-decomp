/* RAC5 role
 * Symbol: func_1B7C28
 * Name: IsLiveTargetWithinReach
 * Kind: descriptive
 * Subsystem: Moby / Target slots
 * Confidence: medium
 * Behavior: Scans the first seven slots of the table that belongs to the
 *   object's target. For every slot with an entry whose flag 0x20 is clear it
 *   copies the entry position, tests it against the target's volume and
 *   returns 1 when the entry is also within 25 units of the object in the
 *   horizontal plane. Returns 0 when no slot passes.
 * Evidence: func_08B060 is the point-in-volume test and gets the volume at
 *   0x2C of the target and the copied position. The slot table is reached
 *   through 0x60 of the target and has 16-byte slots with the entry pointer
 *   first; the body of LEVEL_02 0x1D49F8 is the same with range 10. What the
 *   entries are is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B7C28; one complete USA placement
 */

/* LEVEL_02.REL:0x1B7C28 */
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

extern "C" int func_1B7C28(Object *object)
{
    Vec4 point;
    Vec4 *pos = &object->pos;
    Target *target = object->target;
    SlotTable *table = target->table;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        if (table->IsLive(i)) {
            Copy(&point, &table->At(i)->entry->pos);
            if (func_08B060(target->volume, &point.x)) {
                float dx = object->pos.x - point.x;
                float dz = pos->z - point.z;

                if (dx * dx + dz * dz <= 625.0f) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
