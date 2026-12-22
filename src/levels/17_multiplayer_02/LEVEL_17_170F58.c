/* RAC5 role
 * Symbol: func_170F58
 * Name: MarkSlotDone
 * Kind: inferred
 * Subsystem: Multiplayer / Objects
 * Confidence: medium
 * Behavior: Clears the handle of one slot of an object and marks the slot as
 *   done. When all slots are done, shuts the object down with func_06FF78 and
 *   informs its owner with func_1287B0 when there is one.
 * Evidence: func_171C10 returns 0 while one of the slot marks is still 0.
 *   func_1287B0 sets the state of an object from a category. The kind of
 *   object is not identified.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x170F58; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x170F58 */
extern int func_171C10(unsigned char *);
extern void func_06FF78(void *, int);
extern void func_1287B0(void *);

typedef struct Slot {
    int pad_00;
    int value;
    char pad_08[12];
} Slot;

void func_170F58(unsigned char *state, int index)
{
    unsigned char *base = *(unsigned char **)(state + 0x58);
    unsigned int off = index * sizeof(Slot);

    *(int *)(base + off + 4) = -1;
    *(base + index + 0x84) = 1;
    if (func_171C10(state) != 0) {
        void *item;
        func_06FF78(state, 1);
        item = *(void **)(base + 0x80);
        if (item != 0)
            func_1287B0(item);
    }
}
