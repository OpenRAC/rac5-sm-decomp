/* USA LEVEL_01.REL at 0x16B450. Retained C candidate.
 * Pinned link: 356 of 352 bytes, 82 differing words, first at +0x8.
 * Reopen when this check is possible. Verify the packed-handle call contract before revisiting the slot selection.
 */
typedef struct {
    unsigned int handle;
    char pad_04[0x60];
    float priority;
    int in_use;
} Slot;

extern unsigned char D_0020771C;
extern unsigned short D_0020771E;
extern Slot D_003959F8[8];
extern void func_16B020(unsigned int handle);

unsigned int func_16B450(float priority)
{
    unsigned int i;
    unsigned int lowest = 0;
    Slot *selected = &D_003959F8[0];

    if (!D_0020771C) {
        for (i = 0; i < 8; ++i) {
            func_16B020(D_003959F8[i].handle);
            D_003959F8[i].priority = -1.0f;
            D_003959F8[i].in_use = 0;
        }
        D_0020771C = 1;
    }
    for (i = 0; i < 8; ++i) {
        Slot *slot = &D_003959F8[i];
        if (!slot->in_use) {
            slot->priority = priority;
            slot->in_use = 1;
            slot->handle = (++D_0020771E << 8) | i;
            return slot->handle;
        }
        if (slot->priority < selected->priority) {
            selected = slot;
            lowest = i;
        }
    }
    if (!(selected->priority < priority))
        return 0;
    func_16B020(selected->handle);
    selected->priority = priority;
    selected->in_use = 1;
    selected->handle = (++D_0020771E << 8) | lowest;
    return selected->handle;
}
