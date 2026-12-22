/* RAC5 role
 * Symbol: func_1A25C0
 * Name: SwitchSelectedEntry
 * Kind: inferred
 * Subsystem: Level objects / Target selection
 * Confidence: medium
 * Behavior: Tries to move an object away from its selected entry. When the
 *   selected entry fails func_1A63F8, is of type 5 or 6 and lacks flag 0x20,
 *   it returns 0. Otherwise it runs func_1A1C28 to look for a new entry and
 *   starts action 0x14 when one was found, or refreshes the entries with
 *   func_1A24F0 and starts action 0x1B when none was found. With no selection
 *   before and one after the search it returns 0; in the other cases it
 *   returns 1.
 * Evidence: func_1A1C28 writes the selected index at 0x9D or 0xFF for none,
 *   the byte at 0x9F chooses one of two lists of six entries, and func_19FDD0
 *   is called with the same action numbers by its other callers. What the
 *   actions and the entry types stand for is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A25C0; one complete USA placement
 */

/* LEVEL_03.REL:0x1A25C0 */
typedef struct {
    char pad_00[0x45];
    unsigned char type;
    char pad_46[0x64 - 0x46];
    unsigned int flags;
} Entry;

typedef struct {
    char pad_00[0x9D];
    unsigned char selected;
    char pad_9E;
    unsigned char side;
    char pad_A0[0xE0 - 0xA0];
    Entry *entries[2][6];
} Info;

typedef struct {
    char pad_00[0x54];
    Info *info;
} Object;

extern int func_1A63F8(Entry *entry);
extern void func_1A1C28(Object *object);
extern void func_1A24F0(Object *object);
extern void func_19FDD0(Object *object, int action);

static __inline__ Entry *GetSelected(Info *info)
{
    if (info->side == 0)
        return info->entries[0][info->selected];
    return info->entries[1][info->selected];
}

int func_1A25C0(Object *object)
{
    Info *info = object->info;

    if (info->selected != 0xFF) {
        Entry *entry = GetSelected(info);

        if (!func_1A63F8(entry) && (entry->type == 5 || entry->type == 6) && (entry->flags & 0x20) == 0)
            return 0;
        func_1A1C28(object);
        if (info->selected != 0xFF) {
            func_19FDD0(object, 0x14);
            return 1;
        }
    } else {
        func_1A1C28(object);
        if (info->selected != 0xFF)
            return 0;
    }
    func_1A24F0(object);
    func_19FDD0(object, 0x1B);
    return 1;
}
