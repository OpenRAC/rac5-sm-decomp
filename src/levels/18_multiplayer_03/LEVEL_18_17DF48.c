/* RAC5 role
 * Symbol: func_17DF48
 * Name: MarkSlotDone
 * Kind: inferred
 * Subsystem: Multiplayer / Objects
 * Confidence: medium
 * Behavior: Clears the handle of one slot of an object and marks the slot as
 *   done. When all slots are done, shuts the object down with func_06F008 and
 *   informs its owner with func_127E08 when there is one.
 * Evidence: func_17EC00 returns 0 while one of the slot marks is still 0.
 *   func_127E08 sets the state of an object from a category. The kind of
 *   object is not identified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x17DF48; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x17DF48 */
extern int func_17EC00(unsigned char *);
extern void func_06F008(void *, int);
extern void func_127E08(void *);

typedef struct Slot {
    int pad_00;
    int value;
    char pad_08[12];
} Slot;

void func_17DF48(unsigned char *state, int index)
{
    unsigned char *base = *(unsigned char **)(state + 0x58);
    unsigned int off = index * sizeof(Slot);

    *(int *)(base + off + 4) = -1;
    *(base + index + 0x84) = 1;
    if (func_17EC00(state) != 0) {
        void *item;
        func_06F008(state, 1);
        item = *(void **)(base + 0x80);
        if (item != 0)
            func_127E08(item);
    }
}
