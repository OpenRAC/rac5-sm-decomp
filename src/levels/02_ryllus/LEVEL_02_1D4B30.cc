/* RAC5 role
 * Symbol: func_1D4B30
 * Name: IsTrackedTargetNear
 * Kind: descriptive
 * Subsystem: Moby / Target slots
 * Confidence: medium
 * Behavior: Looks at the slot that the object's target record tracks.
 *   Returns 1 when the slot number is not 0xFF, the slot holds an entry
 *   without flag 0x20, the entry position lies in the target's volume and is
 *   within ten units of the object in the horizontal plane; returns 0
 *   otherwise.
 * Evidence: func_08B060 is the point-in-volume test and gets the volume at
 *   0x2C of the target and a copy of the entry position. The sibling routine
 *   at 0x1D49F8 runs the same tests over the first seven slots of the same
 *   table. What the entries are and what sets the tracked slot number is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D4B30; one complete USA placement
 */

/* LEVEL_02.REL:0x1D4B30 */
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
    SlotTable *table;
    char pad34[0x14];
    unsigned char tracked;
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

inline bool IsNear(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz <= 100.0f;
}

extern "C" int func_1D4B30(Object *object)
{
    Vec4 point;
    Target *target = object->target;
    SlotTable *table = target->table;

    if (target->tracked != 0xFF && table->IsLive(target->tracked)) {
        Copy(&point, &table->At(target->tracked)->entry->pos);
        if (func_08B060(target->volume, &point.x)) {
            return IsNear(&object->pos, &point);
        }
    }
    return 0;
}
